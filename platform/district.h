#include "districts.h"
#ifndef DISTRICT_PATH
#define DISTRICT_PATH "romfs:/district.bin"
#endif
#define P(X,Y,Z) ((V){X,Y,Z,0,0})
static const struct District* localSites[256];
static int localCount;
static void loadDistrict(void){
 localCount=0;
 for(unsigned i=0;i<sizeof districts/sizeof *districts;i++){
  const struct District *s=districts+i;
  if(s->id!=mapId||s->x+s->w>mapW||s->y+s->h>mapH)continue;
  localSites[localCount++]=s;
  int row=s->y+s->end;
  if(row>=mapH)row=s->y? s->y-1:0;
  // Sample the dominant ground around the footprint, excluding object detail.
  unsigned counts[256]={0},best=0;
  for(int dy=0;dy<3&&row+dy<mapH;dy++)for(int x=0;x<s->w;x++){
   unsigned c=mapArt[(row+dy)*mapW+s->x+x];
   if(++counts[c]>counts[best])best=c;
  }
  for(int j=0;j<s->end;j++)for(int x=0;x<s->w;x++){
   int a=(s->y+j)*mapW+s->x+x;
   reliefZ[a]=128;
   unsigned c=mapArt[row*mapW+s->x+(x+j*5)%s->w];
   roofArt[a]=counts[c]*4>=counts[best]?c:best;
  }
 }
}
static void drawDistrict(void){
 for(int i=0;i<localCount;i++){
  const struct District *s=localSites[i];
  int w=s->w,sourceH=s->end-s->eave,r=s->eave-s->top;
  int minHeight=w>=96?32:28;
  int h=sourceH<minHeight?minHeight:sourceH;
  if(sourceH>=28&&sourceH<46)h+=4;
  hx=s->x-fieldOX;hy=s->y+s->end-fieldOY;variant=0;
  if(hx+w< -48||hx>288||hy< -45||hy>240+h+r)continue;
  shopOffset=s->y*mapW+s->x;shopClip=0;
  int flat=s->mode==1,depth=r+5,rise=flat?0:r/3;
  if(depth>70)depth=70;
  if(depth<18)depth=18;
  if(rise>18)rise=18;
  int lip=flat?2:4;
  // Side cladding is sampled from the outer wall of each individual facade.
  for(int k=0;k<2;k++){
   int a=k?w-2:2;
   quad(P(a,depth,h),P(a,0,h),P(a,0,0),P(a,depth,0),-3,k?184:218,k?w-8:3,s->eave,5,sourceH);
   if(w>48&&h>=22)for(int z=6;z+11<h;z+=19)for(int b=6;b+10<depth;b+=17){
    float u=k?a+.2f:a-.2f;
    quad(P(u,b+10,z+10),P(u,b,z+10),P(u,b,z),P(u,b+10,z),0x526581,213,0,0,1,1);
    quad(P(u,b+9,z+9),P(u,b+1,z+9),P(u,b+1,z+2),P(u,b+9,z+2),0x95bfd1,206,0,0,1,1);
   }
  }
  // The map boundary cuts through the front wall on the last street.
  int original=shopOffset,wallRow=s->eave;
  if(sourceH<10)for(int m=0;m<localCount;m++){
   const struct District *donor=localSites[m];
   if(donor->w==w&&donor->end-donor->eave>=29&&donor->mode==0){
    shopOffset=donor->y*mapW+donor->x;wallRow=donor->eave;
    sourceH=donor->end-wallRow;break;
   }
  }
  face(2,0,0,w-4,h,-3,256,2,wallRow,w-4,sourceH);
  shopOffset=original;
  face(0,-2,h,w,lip,-3,232,0,s->eave-lip,w,lip);
  int z=h+lip;
  plane(0,-2,z,w,depth+4,-3,flat?256:196,0,s->top,w,r-lip);
  if(!flat){
   int edge=w/12,peak=depth*4/5;
   quad(P(edge,peak,z+rise),P(w-edge,peak,z+rise),P(w-edge,-2,z),P(edge,-2,z),-3,256,edge,s->top,w-2*edge,r-lip);
   quad(P(edge,depth+2,z),P(w-edge,depth+2,z),P(w-edge,peak,z+rise),P(edge,peak,z+rise),-3,198,edge,s->top,w-2*edge,5);
   for(int a=0;a<2;a++){
    int u=a?w:0,v=a?w-edge:edge;
    quad(P(u,depth+2,z),P(v,peak,z+rise),P(v,-2,z),P(u,-2,z),-3,a?206:242,a?w-edge:0,s->top,edge,r-lip);
    quad(P(u,depth+2,z),P(v,depth+2,z),P(v,peak,z+rise),P(v,peak,z+rise),-3,198,a?w-edge:0,s->top,edge,4);
   }
  }
  if(s->mode==2){
   int a=w/2-16;
   face(a,-4,0,32,h,-3,256,a,s->eave,32,sourceH);
   plane(a,-4,h,32,4,-3,244,a,s->eave,32,2);
   for(int b=a;b<=a+32;b+=32)
    quad(P(b,0,h),P(b,-4,h),P(b,-4,0),P(b,0,0),-3,187,a,s->eave,2,sourceH);
  }
 }
}
#undef P
