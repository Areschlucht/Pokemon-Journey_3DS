#include "forest.h"
static void drawForest(void){
 static uint32_t cached;
 static int first,end;
 int total=sizeof(trees)/sizeof(*trees);
 if(cached!=mapId){
  cached=mapId;
  first=0;
  while(first<total&&trees[first].id!=mapId)first++;
  end=first;
  while(end<total&&trees[end].id==mapId)end++;
 }
 for(int k=first;k<end;k++){
  const struct Tree *t=trees+k;
  int dy=t->y-fieldOY-80;
  if(dy < -145)continue;
  if(dy>160)break;
  int step=490-dy,baseY=80+dy*382/step;
  int green=t->type==2,w=green?48:32,h=green?64:48;
  int left=120+(t->x-fieldOX-120-w/2)*490/step;
  int width=(w*490+step-1)/step,height=h*446/step;
  if(left>=240||left+width<=0||baseY<=0)continue;
  int top=baseY-height;
  int du=w*1024/width,dv=h*1024/height;
  for(int j=top<0?0:top;j<baseY&&j<160;j++){
   const unsigned char *row=(green?safari:crowns[t->type])+w*(((j-top)*dv+dv/2)>>10);
   int i=left<0?0:left,u=(i-left)*du+du/2;
   for(;i<left+width&&i<240;i++,u+=du){
    int color=row[u>>10];
    if(color&&depths[j][i]<=dy){
     fieldFB[j*256+i]=tones[atlasShadows?(color>31?1:color>15?3:2):3][(green?176:0)+(color&15)];
     depths[j][i]=dy;
    }
   }
  }
 }
}
