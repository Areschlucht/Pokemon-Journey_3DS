#include "forest.h"
#include "volume.h"
static int treeStart,treeEnd;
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
 treeStart=first;treeEnd=end;
 for(int k=first;k<end;k++){
  const struct Tree *t=trees+k;
  int dy=t->y-fieldOY-80;
  if(dy < -145)continue;
  if(dy>160)break;
  int step=490-dy,baseY=80+dy*382/step;
  int green=t->type==2,w=green?48:32,h=green?64:48;
  int left=120+(t->x-fieldOX-120-w/2)*490/step;
  int width=(w*490+step-1)/step,height=h*446/step;
  if(left>=246||left+width<=-6||baseY<=0)continue;
  int top=baseY-height;
  int reciprocal=65536/step;
  int du=w*1024/width,dv=h*1024/height;
  for(int j=top<0?0:top;j<baseY&&j<160;j++){
   const unsigned char *row=(green?safari:crowns[t->type])+w*(((j-top)*dv+dv/2)>>10);
   // Project the curved surface along each scanline. Bridge adjacent
   // samples only within a continuous run of opaque foliage.
   const unsigned char *depthRow=volumeDepth[t->type]+w*(((j-top)*dv+dv/2)>>10);
   int last=-1000,u=du/2;
   for(int i=left;i<left+width;i++,u+=du){
    int x=u>>10,color=row[x];
    if(!color){last=-1000;continue;}
    int offset=depthRow[x]-32;
    int X=i+(((i-120)*offset*reciprocal+32768)>>16);
    int depth=dy+offset;
    int light=color>31?1:color>15?3:2;
    if(offset<0&&light==2)light=3;
    int start=last!=-1000&&last<X?last+1:X;
    last=X;
    for(int q=start;q<=X;q++){
     if((unsigned)q>=240||depths[j][q]>depth)continue;
     fieldFB[j*256+q]=tones[atlasShadows?light:3][(green?176:0)+(color&15)];
     depths[j][q]=depth;
    }
   }
  }
 }
}
