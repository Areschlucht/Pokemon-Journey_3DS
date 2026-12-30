#include "field.h"
void preview(int id,int w,int h,unsigned char *pal,unsigned char *img,unsigned char *z,unsigned char *surf,int x,int y,uint16_t *dst){
 mapId=id;mapW=w;mapH=h;mapArt=img;reliefZ=z;roofArt=surf;fieldOX=x-120;fieldOY=y-80;
 for(int i=0;i<256;i++)for(int l=0;l<4;l++){
 int c=tint((pal[3*i]<<16)|(pal[3*i+1]<<8)|pal[3*i+2],148+l*45);
 tones[l][i]=((c>>8)&63488)|((c>>5)&2016)|((c>>3)&31);}
 fieldRender(dst,dst);
}
