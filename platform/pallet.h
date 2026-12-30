#define P(X,Y,Z) ((V){X,Y,Z,0,0})
static bool palletTown(void){return mapId==0x9217b18||mapId==0x928adec;}
static void palletGround(void){
 if(!palletTown()||mapW<320||mapH<224)return;
 for(int k=0;k<3;k++){
  int x=k==2?208:k?224:80,y=k==2?144:48,w=k==2?112:80;
  for(int j=8;j<80;j++)for(int i=0;i<w;i++){
   int u=(y+j)*mapW+x+i;
   roofArt[u]=mapArt[y*mapW+x+(i+j*7)%w];reliefZ[u]=128;
  }
 }
}
static void palletWall(int x,int y,int z,int w,int h,int u,int v,int th){
 quad(P(x,y,z+h),P(x+w,y,z+h),P(x+w,y,z),P(x,y,z),-3,256,u,v,w,th);
}
static void drawPallet(void){
 if(!palletTown()||mapW<320||mapH<224)return;
 for(int k=0;k<3;k++){
  int lab=k==2,w=lab?112:80,x=lab?208:k?224:80,y=lab?144:48;
  hx=x-fieldOX;hy=y+80-fieldOY;
  if(hx< -150||hx>280||hy< -20||hy>265)continue;
  shopOffset=y*mapW+x;shopClip=0;variant=0;
  int height=lab?31:34;
  for(int a=2;a<=w-2;a+=w-4){
   quad(P(a,42,height),P(a,0,height),P(a,0,0),P(a,42,0),-3,193,lab?2:68,lab?50:46,6,29);
   for(int j=3;j<=39;j+=17)
    quad(P(a, j+10,21),P(a,j,21),P(a,j,11),P(a,j+10,11),-3,195,lab?17:42,64,10,10);
  }
  palletWall(2,0,0,w-4,height,2,lab?49:46,lab?31:34);
  if(lab){
   for(int j=0;j<4;j++)palletWall(2,-1,j*2,w-4,2,2,78-j*2,2);
   palletWall(0,-2,31,112,6,0,42,7);
   plane(0,-2,37,80,47,-3,256,0,8,80,34);
   plane(80,-2,37,24,47,-3,256,56,8,24,34);
   plane(104,-2,37,8,47,-3,256,104,8,8,34);
   palletWall(80,10,37,21,10,80,31,6);
   plane(80,10,47,21,21,-3,256,80,11,21,20);
   for(int a=80;a<=101;a+=21)
    quad(P(a,31,47),P(a,10,47),P(a,10,37),P(a,31,37),0x743c4c,208,0,0,1,1);
   for(int a=16;a<=72;a+=56)plane(a,-3,15,24,3,0xb46043,256,0,0,1,1);
  }else{
   palletWall(0,-2,34,80,4,0,42,4);
   plane(0,-2,38,80,46,0xb54343,220,0,0,1,1);
   quad(P(10,42,53),P(68,42,53),P(68,0,53),P(10,0,53),-3,256,10,8,58,33);
   for(int a=0;a<2;a++){
    int edge=a?80:0,ridge=a?68:10;
    quad(P(edge,42,38),P(ridge,42,53),P(ridge,0,53),P(edge,0,38),-3,a?206:256,a?68:0,16,a?12:10,24);
   }
   for(int j=0;j<15;j++){
    int inset=(j*10+7)/15;
    palletWall(inset,0,38+j,80-2*inset,1,inset,40-j,1);
   }
   for(int a=16;a<=40;a+=24)plane(a,-2,21,23,2,0x939bb0,256,0,0,1,1);
  }
 }
}
#undef P
