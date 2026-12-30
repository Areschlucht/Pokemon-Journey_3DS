#include "tiles.h"
typedef struct {float x,y,z,u,v;} V;
static uint16_t *fieldFB;
static float depths[160][240];
static int room,variant,hx,hy;

static V project(V a){
 float x=hx+a.x-120,y=hy-a.y-80;

 float scale=1.f/(1.f-y/490.f);
 return (V){120+x*scale,80+(y*.78f-a.z*.91f)*scale,y+.05f*a.z,a.u,a.v};
}
static int fieldTint(int c,int l){return (((c>>16)*l>>8)<<16)|((((c>>8)&255)*l>>8)<<8)|((c&255)*l>>8);}
static int tint(int c,int l){
 if(!atlasShadows)return c;
 return (((c>>16)*l>>8)<<16)|((((c>>8)&255)*l>>8)<<8)|((c&255)*l>>8);
}
static int houseTex(int u,int v){
 if(room)return insidePal[inside[v][u]];
 if(v<46&&u>=46&&u<66&&v>=8&&v<40)u-=24;
 return outsidePal[outside[v][u]];
}
static void tri(V a,V b,V c,int color,int light){
 float bx=b.x-a.x,by=b.y-a.y,cx=c.x-a.x,cy=c.y-a.y;
 float det=bx*cy-cx*by;
 if(fabsf(det)<.01f)return;
 float inv=1.f/det;
 int x0=fmaxf(0,fminf(a.x,fminf(b.x,c.x))),x1=fminf(239,fmaxf(a.x,fmaxf(b.x,c.x)));
 int y0=fmaxf(0,fminf(a.y,fminf(b.y,c.y))),y1=fminf(159,fmaxf(a.y,fmaxf(b.y,c.y)));
 for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
  float i=((x+.5f-a.x)*cy-(y+.5f-a.y)*cx)*inv,j=((y+.5f-a.y)*bx-(x+.5f-a.x)*by)*inv;
  if(i<-.00001f||j<-.00001f||i+j>1.00001f)continue;
  float z=a.z+(b.z-a.z)*i+(c.z-a.z)*j;
  if(z<depths[y][x])continue;
  int rgb=color;
  if(color<0){
   int u=a.u+(b.u-a.u)*i+(c.u-a.u)*j,v=a.v+(b.v-a.v)*i+(c.v-a.v)*j;
   rgb=color==-3?shopSample(u,v):color==-2?outsidePal[outside[v][u]]:houseTex(u,v);
  }
  depths[y][x]=z;rgb=tint(rgb,light);fieldFB[256*y+x]=((rgb>>8)&0xf800)|((rgb>>5)&0x7e0)|((rgb>>3)&31);
 }
}
static void quad(V a,V b,V c,V d,int color,int light,int u,int v,int w,int h){
 a.u=d.u=u+.001f;b.u=c.u=u+w-.001f;a.v=b.v=v+.001f;c.v=d.v=v+h-.001f;
 a=project(a);b=project(b);c=project(c);d=project(d);
 tri(a,b,c,color,light);tri(a,c,d,color,light);
}
#define P(X,Y,Z) ((V){X,Y,Z,0,0})
static void plane(float x,float y,float z,float w,float h,int c,int l,int u,int v,int sw,int sh){
 quad(P(x,y+h,z),P(x+w,y+h,z),P(x+w,y,z),P(x,y,z),c,l,u,v,sw,sh);
}
static void face(float x,float y,float z,float w,float h,int c,int l,int u,int v,int sw,int sh){
 quad(P(x,y,z+h),P(x+w,y,z+h),P(x+w,y,z),P(x,y,z),c,l,u,v,sw,sh);
}
#define top(x,y,z,w,d,c) plane(x,y,z,w,d,c,256,0,0,1,1)
#define front(x,y,z,w,h,c) face(x,y,z,w,h,c,256,0,0,1,1)
#define tile(x,y,z,w,d,u,v,sw,sh) plane(x,y,z,w,d,-1,256,u,v,sw,sh)
#define panel(x,y,z,w,h,u,v,sw,sh) face(x,y,z,w,h,-1,256,u,v,sw,sh)
static void box(float x,float y,float z,float w,float d,float h,int c){
 top(x,y,z+h,w,d,c);front(x,y,z,w,h,tint(c,218));front(x,y+d,z,w,h,tint(c,180));
 for(int i=0;i<2;i++){
  float a=x+i*w;
  quad(P(a,y,z+h),P(a,y+d,z+h),P(a,y+d,z),P(a,y,z),c,i?175:212,0,0,1,1);
 }
}
static void house(void){
 if(variant==1){
  box(2,0,0,60,41,26,0xcadbea);
  for(int i=0;i<2;i++)panel(2+30*i,-.2,0,30,23,34,46,30,10);
  front(2,-.3,22,60,4,0x798496);
  box(2,-7,0,60,7,7,0x967649);
  for(int i=0;i<2;i++){
   panel(2+30*i,-7.1,0,30,7,32,65,30,7);
   tile(2+30*i,-7,7.1,30,7,32,56,30,9);
  }
  for(int j=6;j<62;j+=8){
   box(j-3,-6,7.2,6,4,2,0x318e73);
   box(j-2,-5,9.2,4,3,1,j%3?0xffbe48:0x9bdffc);
   top(j,-4,10.3,1,1,0xfff3b2);
  }
  box(0,-3,25,64,47,2,0x46516a);
  quad(P(0,20,39),P(64,20,39),P(64,-3,27),P(0,-3,27),-1,256,0,20,64,25);
  quad(P(0,44,27),P(64,44,27),P(64,20,39),P(0,20,39),-1,245,0,10,64,6);
  box(0,18,38,64,4,2,0x467742);
  tile(0,18,40.1,64,4,0,16,64,4);
  box(32,9,33,16,14,13,0x9d763f);
  face(32,8.9,33,16,13,-2,256,48,23,16,12);
  box(31,8,45,18,16,2,0xe2a447);
  plane(32,9,47.1,16,14,-2,256,48,8,16,16);
  return;
 }
 box(2,0,0,76,41,26,0xcadbea);
 for(int side=0;side<2;side++){
  float a=side?78.1:1.9;
  for(int j=0;j<2;j++){
   float b=7+18*j;
   quad(P(a,b,21),P(a,b+13,21),P(a,b+13,12),P(a,b,12),-1,190,41,48,13,8);
  }
  for(int j=0;j<2;j++)box(a-.5,j*39,0,1,2,26,0x59607c);
 }
 panel(2,-.05,0,76,26,2,46,76,10); if(variant==1)panel(2,-.1,0,34,26,36,46,34,10);
 if(variant!=1)panel(16,-.15,0,16,22,16,47,16,17);
 for(int i=0;i<2;i++){
  if(variant==2)continue;
  int x=i?32:2,w=i?46:(variant?30:14);
  front(x,-.1,0,w,10,0xa3b5c3);
  box(x,-7,0,w,7,7,0x967649);
  panel(x,-7.1,0,w,7,x,65,w,7);
  tile(x,-7,7.1,w,7,i?x:2,56,i?w:14,9);
  for(int j=x+3;j<x+w-2;j+=6){
   box(j-2,-6,7.2,5,4,2,0x318e73);
   box(j-1,-5,9.2,3,3,1,j%3?0xffbe48:0x9bdffc);
   top(j,-4,10.3,1,1,0xfff3b2);
  }
 }
 front(2,-.2,22,76,4,0x798496);
 box(0,-3,25,80,47,2,0x46516a);
 for(int i=0;i<2;i++){
  float x=i?78:2;
  quad(P(x,0,27),P(x,20,39),P(x,41,27),P(x,41,27),0x6ba34c,180,0,0,1,1);
 }
 quad(P(0,20,39),P(80,20,39),P(80,-3,27),P(0,-3,27),-1,256,0,20,80,25);
 quad(P(0,44,27),P(80,44,27),P(80,20,39),P(0,20,39),-1,245,0,10,80,6);
 box(0,18,38,80,4,2,0x467742);
 tile(0,18,40.1,80,4,0,16,80,4);
 box(48,9,33,16,14,13,0x9d763f);
 face(48,8.9,33,16,13,-2,256,48,23,16,12);
 box(47,8,45,18,16,2,0xe2a447);
 plane(48,9,47.1,16,14,-2,256,48,8,16,16);
}
static void interior(void){
 box(0,0,-4,176,112,4,0x645836);
 for(int j=0;j<7;j++)for(int i=0;i<11;i++)tile(i*16,j*16,.02,16,16,16,64,16,16);
 box(-3,110,0,182,4,32,0xcac1a3);
 panel(0,109.9,0,176,32,0,0,176,32);
 for(int i=0;i<2;i++)box(i?176:-3,0,0,3,111,32,0xe6e1ca);
 tile(48,16,.2,96,64,48,48,96,64);
 for(int i=0;i<8;i++)tile(64+i*8,30,.24,8,36,56,62,7,36);
 tile(48,0,.2,48,16,48,112,48,16);
 for(int i=0;i<3;i++){
  int x=i==2?80:i*32,w=i==2?16:32,h=i==1?33:i==2?29:19;
  top(x,82,.3,w+4,26,0x847537);
  box(x,86,0,w,22,h,0x97928c);
  if(!i)panel(x,85.9,0,w,h,x,32,w,8);
  else panel(x,85.9,0,w,h,x,10,w,30);
  if(!i)tile(x,86,h+.1,w,22,0,15,32,17);
  else{
   top(x,86,h+.1,w,22,0x53576a);
   top(x+1,87,h+.2,w-2,20,i==1?0xeed884:0xd9d7c8);
   top(x+2,88,h+.3,w-4,2,0xfffce6);
  }
 }
 for(int i=0;i<2;i++){
  int x=i?160:0;
  box(x+3,4,0,10,9,10,0x79778b);
  panel(x+3,3.9,0,10,10,x+3,116,10,12);
  for(int j=0;j<3;j++){
   int s=14-4*j;
   box(x+8-s/2,9-s/2,10+j*3,s,s,4,j==0?0x398557:j==1?0x6bb85b:0xabde6c);
   tile(x+8-s/2,9-s/2,14.1+j*3,s,s,x+8-s/2,106-s/2,s,s);
  }
 }
 top(81,28,.32,33,32,0x498c52);
 for(int i=0;i<2;i++)for(int j=0;j<2;j++){
  box(83+24*i,35+23*j,0,3,3,15,0x654737);
  int x=i?116:64,y=34+j*17;
  for(int k=0;k<2;k++)for(int n=0;n<2;n++)box(x+k*10,y+n*9,0,2,2,7,0x42456a);
  box(x,y,7,12,11,3,0x5291b5);
  tile(x,y,10.1,12,11,66,71,10,6);
  box(x+10*i,y,9,2,11,9,0x809ed8);
 }
 box(81,32,14,30,30,4,0x765136);
 tile(81,32,18.1,30,30,81,65,30,26);
}

#undef P
#undef top
#undef front
#undef panel
#undef tile
