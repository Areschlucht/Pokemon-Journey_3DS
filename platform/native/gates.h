// Gates are rebuilt from trainer victories whenever the room is loaded.
static void openFloor(int x,int y,int sx,int sy){
 int k=y*areas[current].w+x;
 solid[k]&=~3;
 for(int j=0;j<16;j++){
  int dst=(16*y+j)*mapW+16*x,src=(16*sy+j)*mapW+16*sx;
  memcpy(mapArt+dst,mapArt+src,16);
  if(modeled(mapId)){
   memcpy(reliefZ+dst,reliefZ+src,16);
   memcpy(roofArt+dst,roofArt+src,16);
  }
 }
}
#include "hazards.h"
static void refreshGates(void){
 cracks=0;openMansion();
 if(current==293&&beaten(1000)){
  openFloor(5,6,5,5);openFloor(5,7,5,5);
 }
 if(current>=80&&current<=82){openFloor(6,11,6,10);openFloor(6,12,6,10);}
 if(current!=325)return;
 static const int locks[][4]={{25,11,26,8},{25,4,21,5},{17,5,17,8},{16,11,17,15},{16,18,11,22},{4,19,5,16},{4,11,5,8}};
 for(int j=0;j<7;j++){
  const int*l=locks[j];int i=personAt(l[0],l[1]);
  if(i<0||!duels[i].tid||!beaten(duels[i].tid))continue;
  for(int y=0;y<2;y++)for(int x=0;x<(j==1||j==4?1:2);x++)
   openFloor(l[2]+x,l[3]+y,26,11);
 }
}
static int binFacing(void){
 if(current!=293||remain||beaten(1000))return -1;
 int x=px/16+vx[dir],y=py/16+vy[dir];
 return x>=1&&x<=9&&x%2&&y>=10&&y<=14&&!(y%2)?x/2+5*((y-10)/2):-1;
}
static int firstBin=-1,nextBin=-1;
static void checkBin(int bin){
 int line=LOCK_PAGE+2;
 if(firstBin<0)firstBin=rand()%15;
 if(nextBin>=0){
  if(bin==nextBin){victories[125]|=1;refreshGates();line+=3;}
  else line+=2;
  firstBin=nextBin=-1;
 }else if(bin==firstBin){
  int choices[4],n=0;
  if(bin%5)choices[n++]=bin-1;
  if(bin%5<4)choices[n++]=bin+1;
  if(bin>=5)choices[n++]=bin-5;
  if(bin<10)choices[n++]=bin+5;
  nextBin=choices[rand()%n];line++;
 }
 talking=pending=-1;page=line;endPage=line+1;
}
