#include <stdint.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
typedef struct{float x,y,z,u,v;} V;
void render3d(uint8_t *dst,int W,int H,uint8_t *src,int tw,int th,float *mesh,int n,float angle,float pitch,float center,float base,float scale){
 float *zbuf=calloc(W*H,sizeof(float));
 float ca=cosf(angle),sa=sinf(angle),cp=cosf(pitch),sp=sinf(pitch);
 for(int j=0;j<n;j++,mesh+=18){
 V v[4];
 for(int k=0;k<4;k++){
  float x=mesh[3*k]-tw/2,y=mesh[3*k+1]-center,z=mesh[3*k+2]-base;
  float t=x*sa+y*ca;
  v[k]=(V){W*.5f+(x*ca-y*sa)*scale,H*.5f+(-t*sp-z*cp)*scale,1000-t*cp+z*sp,mesh[12]+((k==1||k==2)?mesh[14]-.001:.001),mesh[13]+(k>=2?mesh[15]-.001:.001)};
 }
 for(int k=1;k<=2;k++){
  V a=v[0],b=v[k],c=v[k+1];float bx=b.x-a.x,by=b.y-a.y,cx=c.x-a.x,cy=c.y-a.y,det=bx*cy-cx*by;
  if(fabsf(det)<.001f)continue;
  for(int y=fmaxf(0,fminf(a.y,fminf(b.y,c.y)));y<H&&y<=fmaxf(a.y,fmaxf(b.y,c.y));y++)
  for(int x=fmaxf(0,fminf(a.x,fminf(b.x,c.x)));x<W&&x<=fmaxf(a.x,fmaxf(b.x,c.x));x++){
   float i=((x+.5f-a.x)*cy-(y+.5f-a.y)*cx)/det,l=((y+.5f-a.y)*bx-(x+.5f-a.x)*by)/det;
   if(i<-.00001||l<-.00001||i+l>1.00001)continue;
   float z=a.z+i*(b.z-a.z)+l*(c.z-a.z);
   int p=y*W+x;if(z<zbuf[p])continue;zbuf[p]=z;
   int u=a.u+i*(b.u-a.u)+l*(c.u-a.u),t=a.v+i*(b.v-a.v)+l*(c.v-a.v);
   int rgb=mesh[16];for(int d=0;d<3;d++)dst[p*4+d]=(rgb>=0?(rgb>>(16-8*d))&255:src[3*(t*tw+u)+d])*mesh[17];
   dst[p*4+3]=255;
  }
 }
 }
 free(zbuf);
}
