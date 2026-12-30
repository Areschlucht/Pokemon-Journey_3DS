#include "roomdata.h"
#ifndef ROOM_PATH
#define ROOM_PATH "romfs:/rooms.bin"
#endif
static bool isInterior;
#define P(X,Y,Z) ((V){X,Y,Z,0,0})
static void roomWalls(void){
 static const int strip[]={48,48,32,49,49,80,48,48,48,56,0,0,80,24,80,56,56,88,16,16,16,32,64,64,64,80};
 unsigned i=0;
 while(i<sizeof indoorLayouts/sizeof *indoorLayouts&&indoorLayouts[i].id!=mapId)i++;
 if(i>=sizeof strip/sizeof *strip)return;
 hx=-fieldOX;hy=32-fieldOY;shopOffset=0;
 int inset=(i==12||i==21||i==22||i==25)?16:(i==15||i==16)?8:0,cut=i<5?16:inset,run=mapH-32-(i<5?16:0);
 int rows=i==3||i==4?23:i==10?16:i==11?16:30;
 int cap=i>=18&&i<=20?6:1;
 face(cut,0,0,mapW-2*cut,34,-3,246,cut,cap+1,mapW-2*cut,31-cap);
 plane(cut-11,0,34,mapW-2*cut+22,5,-3,256,strip[i],cap,8,5);
 for(int k=0;k<2;k++){
  int x=k?mapW-inset:inset,dir=k?-1:1;
  face(k?mapW-cut:cut-7,0,0,7,34,-3,246,strip[i],cap+1,8,rows-cap-1);
  for(int a=0;a<run;a+=16){
   int b=a+16>run?run:a+16;
   int u=x+(a?0:cut-inset)*dir;
   int v=x;
   int L=k?201:224;
   quad(P(u-7*dir,-a,34),P(v-7*dir,-b,34),P(v,-b,0),P(u,-a,0),-3,L,strip[i],cap+1,8,rows-cap-1);
   quad(P(u-7*dir,-a,34),P(v-7*dir,-b,34),P(v-11*dir,-b,34),P(u-11*dir,-a,34),-3,256,strip[i],cap,8,5);
   quad(P(u,-a,4),P(v,-b,4),P(v,-b,0),P(u,-a,0),-3,170,strip[i],rows-4,8,4);
  }
 }
}
#undef P
static void drawFurniture(void){
 variant=0;shopClip=0;
 hx=-fieldOX;hy=mapH-fieldOY;
 roomWalls();
 for(unsigned i=0;i<sizeof furniture/sizeof *furniture;i++){
  const struct Furniture*f=furniture+i;
  if(f->id!=mapId)continue;
  if(f->kind==4)continue;
  hx=f->x-fieldOX;hy=f->y+f->h-fieldOY;
  int w=f->w,d=f->d,z=f->z,b=0,s=f->split;
  shopOffset=f->y*mapW+f->x;
  if(f->kind==5){b=17;z+=b;hy+=7;}
  if(f->kind!=5&&atlasShadows)plane(1,-2,.25,w+2,d,0x948979,256,0,0,1,1);
  if(f->kind>=1&&f->kind<=3){
   b=z-4;
   for(int i=0;i<4;i++)box(i&1?w-5:2,i&2?d-4:1,0,3,3,b,0x755544);
   if(f->kind>1)box(f->kind==2?0:w-3,0,z,3,d,8,0x94684e);
  }
  box(0,0,b,w,d,z-b,f->kind==4?0xd4cabe:0x96897d);
  face(0,-.12,b,w,z-b,-3,231,0,s,w,f->h-s);
  plane(0,0,z+.15,w,d,-3,256,0,0,w,s);
 }
}
