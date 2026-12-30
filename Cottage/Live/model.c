#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#ifdef __3DS__
#include <3ds.h>
#endif
#include "tiles.h"
typedef struct {float x,y,z,u,v;} V;
static unsigned int frame[240][400];
static float depth[240][400];
static int room,flat;
static float cs,sn,up,forward,scale;
static V project(V a){
 float x=a.x-(room?88:40),y=a.y-(room?54:20),z=a.z-(room?13:17);
 float d=x*sn-y*cs;
 return (V){200+(x*cs+y*sn)*scale,120+(d*up-z*forward)*scale,d*forward+z*up,a.u,a.v};
}
static int tint(int c,int l){
 return (((c>>16)*l>>8)<<16)|((((c>>8)&255)*l>>8)<<8)|((c&255)*l>>8);
}
static int tex(int u,int v){
 if(room)return insidePal[inside[v][u]];
 if(v<46&&u>=46&&u<66&&v>=8&&v<40)u-=24;
 return outsidePal[outside[v][u]];
}
static void tri(V a,V b,V c,int color,int light){
 float bx=b.x-a.x,by=b.y-a.y,cx=c.x-a.x,cy=c.y-a.y;
 float det=bx*cy-cx*by;
 if(fabsf(det)<.01f)return;
 float inv=1.f/det;
 int x0=fmaxf(0,fminf(a.x,fminf(b.x,c.x))),x1=fminf(399,fmaxf(a.x,fmaxf(b.x,c.x)));
 int y0=fmaxf(0,fminf(a.y,fminf(b.y,c.y))),y1=fminf(239,fmaxf(a.y,fmaxf(b.y,c.y)));
 for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
  float i=((x+.5f-a.x)*cy-(y+.5f-a.y)*cx)*inv,j=((y+.5f-a.y)*bx-(x+.5f-a.x)*by)*inv;
  if(i<-.00001f||j<-.00001f||i+j>1.00001f)continue;
  float z=a.z+(b.z-a.z)*i+(c.z-a.z)*j;
  if(z<depth[y][x])continue;
  int rgb=color;
  if(color<0){
   int u=a.u+(b.u-a.u)*i+(c.u-a.u)*j,v=a.v+(b.v-a.v)*i+(c.v-a.v)*j;
   rgb=color==-2?outsidePal[outside[v][u]]:tex(u,v);
  }
  depth[y][x]=z;frame[y][x]=tint(rgb,light);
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
 top(-180,-150,-.2,440,360,0xb4ac7b);
 for(int j=-6;j<=6;j++)for(int i=-7;i<=7;i++){
  int x=i*15+(j&1)*7,y=j*12;
  top(x,y,-.15,2,1,0xc5c5a4);top(x+5,y+5,-.15,1,2,0xa09860);
 }
 top(1,-5,-.1,83,49,0x948e61);top(6,1,-.09,84,38,0x948e61);
 box(2,0,0,76,41,26,0xcadbea);
 for(int side=0;side<2;side++){
  float a=side?78.1:1.9;
  for(int j=0;j<2;j++){
   float b=7+18*j;
   quad(P(a,b,21),P(a,b+13,21),P(a,b+13,12),P(a,b,12),-1,190,41,48,13,8);
  }
  for(int j=0;j<2;j++)box(a-.5,j*39,0,1,2,26,0x59607c);
 }
 panel(2,-.05,0,76,26,2,46,76,10);
 panel(16,-.15,0,16,22,16,47,16,17);
 for(int i=0;i<2;i++){
  int x=i?32:2,w=i?46:14;
  front(x,-.1,0,w,10,0xa3b5c3);
  box(x,-7,0,w,7,7,0x967649);
  panel(x,-7.1,0,w,7,x,65,w,7);
  tile(x,-7,7.1,w,7,x,56,w,9);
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
static void draw(float yaw,float pitch,float zoom){
 for(int i=0;i<240;i++)for(int j=0;j<400;j++){frame[i][j]=0x191927;depth[i][j]=-10000;}
 cs=cosf(yaw);sn=sinf(yaw);up=sinf(pitch);forward=cosf(pitch);scale=(room?fminf(1.54f,222.f/(up*(176*fabsf(sn)+114*cs)+34*forward)):2.79f)*zoom;
 if(flat){
  int w=room?176:80,h=room?144:80,s=room?1:3;
  for(int y=0;y<h*s;y++)for(int x=0;x<w*s;x++)frame[120-h*s/2+y][200-w*s/2+x]=room?tex(x/s,y/s):outsidePal[outside[y/s][x/s]];
 }else if(room)interior();else house();
}
#ifdef __3DS__
int main(void){
 gfxInitDefault();float yaw=0,pitch=.67f,zoom=1;int dirty=1;
 gfxSetDoubleBuffering(GFX_TOP,false);gfxSetDoubleBuffering(GFX_BOTTOM,false);
 memset(gfxGetFramebuffer(GFX_BOTTOM,GFX_LEFT,NULL,NULL),0,320*240*3);
 while(aptMainLoop()){
  hidScanInput();u32 k=hidKeysDown(),h=hidKeysHeld();if(k&KEY_START)break;
  if(k&(KEY_A|KEY_B)){room=!!(k&KEY_A);zoom=1;yaw=0;pitch=.67f;dirty=1;}
  if(k&KEY_X){flat=!flat;dirty=1;}
  if(h&(KEY_LEFT|KEY_RIGHT|KEY_UP|KEY_DOWN|KEY_L|KEY_R)){
   yaw=fminf(.85,fmaxf(-.85,yaw+((!!(h&KEY_RIGHT))-(!!(h&KEY_LEFT)))*.035f));
   pitch=fminf(1.1,fmaxf(.32,pitch+((!!(h&KEY_UP))-(!!(h&KEY_DOWN)))*.025f));
   zoom=fminf(1.7,fmaxf(.65,zoom+((!!(h&KEY_R))-(!!(h&KEY_L)))*.02f));dirty=1;
  }
  if(k&KEY_TOUCH){touchPosition t;hidTouchRead(&t);if(t.py>176){if(t.px<107)room=0;else if(t.px>213)room=1;else flat=!flat;zoom=1;}dirty=1;}
  if(h&KEY_TOUCH){touchPosition t;hidTouchRead(&t);if(t.py<=176){yaw=(t.px-160)*.005f;pitch=.36f+t.py*.004f;dirty=1;}}
  if(dirty){draw(yaw,pitch,zoom);u8 *p=gfxGetFramebuffer(GFX_TOP,GFX_LEFT,NULL,NULL);
   for(int x=0;x<400;x++)for(int y=239;y>=0;y--){unsigned c=frame[y][x];*p++=c;*p++=c>>8;*p++=c>>16;}
   gfxFlushBuffers();dirty=0;}
  gspWaitForVBlank();
 }
 gfxExit();return 0;
}
#else
int main(void){
 for(int i=0;i<6;i++){room=i/3;flat=i%3==2;draw(i%3==1?.51f:0,room?.78f:.64f,1);
 char path[40];sprintf(path,"view%d.ppm",i);FILE*f=fopen(path,"wb");fprintf(f,"P6\n400 240\n255\n");
 for(int y=0;y<240;y++)for(int x=0;x<400;x++){int c=frame[y][x];fputc(c>>16,f);fputc(c>>8,f);fputc(c,f);}fclose(f);}
}
#endif
