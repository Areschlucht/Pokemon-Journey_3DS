// One 32x32, 4-bit animation cached per active party leader.
static struct {
 int species;
 bool hasRight;
 uint16_t palette[16];
 uint8_t tiles[8*512];
} follower;

static bool loadFollower(int n){
 if(n<=0||n>=1550)return false;
 if(follower.species==n)return true;
 FILE*f=fopen(DATA "follow.bin","rb");
 if(!f)return false;
 follower.species=0;
 uint32_t entry=0;
 bool ok=fseek(f,n*4,SEEK_SET)==0&&fread(&entry,4,1,f)==1&&entry>=1550*4;
 follower.hasRight=entry&1;
 size_t count=follower.hasRight?8:6;
 ok=ok&&fseek(f,entry&~1u,SEEK_SET)==0&&
  fread(follower.palette,sizeof follower.palette,1,f)==1&&
  fread(follower.tiles,512,count,f)==count;
 fclose(f);
 if(ok)follower.species=n;
 return ok;
}

static void drawFollower(int x,int y,int facing){
 if(!party.count||!loadFollower(party.slot[0].n))return;
 int frame=facing==1?0:facing==0?2:facing==2&&follower.hasRight?6:4;
 bool flip=facing==2&&!follower.hasRight;
 if(remain>=6&&remain<=12)frame++;
 const uint8_t*tiles=follower.tiles+512*frame;
 for(int j=0;j<32;j++)for(int i=0;i<32;i++){
  int u=x+i-16,v=y+j-24;
  if((unsigned)u>=240||(unsigned)v>=160)continue;
  int sx=flip?31-i:i;
  int k=(j/8*4+sx/8)*32+(j%8)*4+(sx%8)/2;
  int p=(tiles[k]>>(4*(sx&1)))&15;
  if(p){scene[v][u]=follower.palette[p];actor[v][u]=1;}
 }
}
