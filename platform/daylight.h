// Journey 1.0.3 local calendar. Read only on matched outdoor maps.
static int worldMinute=720;
static void journeyClock(const uint8_t *ram){
 const uint8_t *c=ram+0x2b5;
 worldMinute=(c[0]>=1&&c[0]<=12&&c[1]>=1&&c[1]<=31&&c[2]<7&&c[3]<24&&c[4]<60&&c[5]<60)?60*c[3]+c[4]:720;
}
static int sunX,sunDepth;
static uint16_t channels[2][3][64];
static void sunlight(void){
 // minute, RGB gains, horizontal displacement, shadow depth, light remaining in shade
 static const int sky[][7]={
 {0,118,149,207,0,6,235},{300,118,149,207,0,6,235},
 {390,256,186,149,32,14,205},{540,256,241,222,21,12,186},
 {720,256,256,256,0,7,190},{900,256,246,232,-20,12,186},
 {1080,256,175,129,-32,14,205},{1170,164,151,205,-10,8,227},
 {1260,118,149,207,0,6,235},{1440,118,149,207,0,6,235}};
 static int last=-1;
 if(last==worldMinute)return;
 last=worldMinute;
 int k=0,v[7];
 while(sky[k+1][0]<last)k++;
 int span=sky[k+1][0]-sky[k][0];
 for(int i=1;i<7;i++)v[i]=sky[k][i]+(sky[k+1][i]-sky[k][i])*(last-sky[k][0])/span;
 sunX=v[4];sunDepth=v[5];
 for(int s=0;s<2;s++)for(int c=0;c<3;c++)for(int x=0;x<(c==1?64:32);x++)
  channels[s][c][x]=((x*v[c+1]*(s?v[6]:256)+32768)>>16)<<(c==0?11:c==1?5:0);
}
static uint8_t shade[160][240];
static void castShade(int x,int y,int width,int tree){
 if(x+width+40<0||x>280||y< -75||y>210)return;
 int d=tree?sunDepth*2/3:sunDepth;
 for(int j=-d;j<=d;j++){
  int dy=y+j-80,step=490-dy,sy=80+dy*382/step;
  if((unsigned)sy>=160)continue;
  int off=sunX*(j+d)/(2*d),a,b;
  if(tree){
   int r=width/2-width*j*j/(3*d*d);
   int cx=x+width/2+off*2/3;
   a=cx-r;b=cx+r;
  }else{
   a=x+(off<0?off:0);b=x+width+(off>0?off:0);
  }
  a=120+(a-120)*490/step;b=120+(b-120)*490/step;
  if(a<0)a=0;
  if(b>240)b=240;
  if(b>a)memset(shade[sy]+a,1,b-a);
 }
}
static void outdoorLight(uint16_t *out){
 sunlight();memset(shade,0,sizeof shade);
 for(unsigned i=0;i<sizeof(storeSites)/sizeof(*storeSites);i++){
  const struct StoreSite *s=storeSites+i;
  if(s->id==mapId)castShade(s->x-fieldOX,s->y-fieldOY,s->mart?64:80,0);
 }
 for(int i=0;i<localCount;i++){const struct District*s=localSites[i];castShade(s->x-fieldOX,s->y+s->end-fieldOY,s->w,0);}
 if(palletTown()){castShade(80-fieldOX,128-fieldOY,80,0);castShade(224-fieldOX,128-fieldOY,80,0);castShade(208-fieldOX,224-fieldOY,112,0);}
 if(mapId==0x928a7cc){castShade(496-fieldOX,306-fieldOY,80,0);castShade(480-fieldOX,434-fieldOY,80,0);}
 if(mapId==0x9218a3c){castShade(384-fieldOX,194-fieldOY,80,0);castShade(384-fieldOX,306-fieldOY,80,0);}
 if(mapId==0x92b8ff0)castShade(304-fieldOX,162-fieldOY,80,0);
 for(int i=treeStart;i<treeEnd;i++){
  const struct Tree *t=trees+i;
  int w=t->type==2?44:30;
  castShade(t->x-fieldOX-w/2,t->y-fieldOY-4,w,1);
 }
 for(int y=0;y<160;y++)for(int x=0;x<240;x++){
  int v=out[y*256+x],d=(int)depths[y][x];
  int ground=shade[y][x]&&d>=-145&&d<=158&&abs(80+d*382/(490-d)-y)<=1;
  uint16_t (*lut)[64]=channels[ground];
  out[y*256+x]=lut[0][v>>11]|lut[1][(v>>5)&63]|lut[2][v&31];
 }
}
// Contact shadows for compact moving silhouettes. Clip against the ground.
static void spriteShade(uint16_t *out,int cx,int base,int width,int h){
 int r=width/2;
 if(r<3)r=3;
 if(r>10)r=10;
 int length=2+h*sunDepth/65;
 int shift=h*sunX/64;
 for(int y=-2;y<=length;y++){
  int j=base+y;
  if((unsigned)j>=160)continue;
  int off=shift*(y+2)/(length+2);
  int radius=r-((2*y-length+2)*(2*y-length+2)*r)/(2*(length+2)*(length+2));
  for(int x=cx+off-radius;x<=cx+off+radius;x++){
   if((unsigned)x>=240||shade[j][x])continue;
   int d=(int)depths[j][x];
   if(d< -145||d>158||abs(80+d*382/(490-d)-j)>1)continue;
   int c=out[j*256+x];
   out[j*256+x]=((c>>1)&0x7bef)+((c>>2)&0x39e7);
   shade[j][x]=1;
  }
 }
}
static void actorLights(uint16_t *out,const uint16_t *queue,int n,int left,int right,int top,int foot){
 if(n<30||foot-top<5||foot-top>51||right-left>48||right-left<4)return;
 // The trainer's 16x24 cell can touch the following sprite. Partition
 // the connected pixels at the cell boundary before finding each foot.
 int near=left<=122&&right>=117&&top<=81&&foot>=79;
 int split=0;
 if(near){
  if(foot>=95)split=1;
  else if(top<=56)split=2;
  else if(left<=104)split=3;
  else if(right>=135)split=4;
 }
 int lo[2]={240,240},hi[2]={-1,-1},y0[2]={160,160},y1[2]={-1,-1},count[2]={0,0};
 for(int i=0;i<n;i++){
  int x=queue[i]%240,y=queue[i]/240;
  int b=split==1?y>=88:split==2?y<64:split==3?x<112:split==4?x>=128:0;
  if(x<lo[b])lo[b]=x;
  if(x>hi[b])hi[b]=x;
  if(y<y0[b])y0[b]=y;
  if(y>y1[b])y1[b]=y;
  count[b]++;
 }
 for(int b=0;b<=!!split;b++){
  int w=hi[b]-lo[b]+1,h=y1[b]-y0[b]+1;
  if(count[b]<30||h<6||w<5||w>26||h>33)continue;
  int d=y1[b]-80;
  spriteShade(out,120+((lo[b]+hi[b])/2-120)*490/(490-d),80+382*d/(490-d),w,h);
 }
}
