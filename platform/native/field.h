#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include "services.h"
#ifndef FIELD_PATH
#define FIELD_PATH "romfs:/field.bin"
#endif
static bool fieldEnabled,fieldVisible;
static int mapW,mapH;
static uint32_t mapId;
static unsigned char *mapArt,*reliefZ,*roofArt;
static uint16_t tones[4][256];
static uint8_t actor[160][240];
#include "trainer.h"
static int fieldOX,fieldOY;
static int shopOffset,shopClip;
static uint32_t shopRGB[256];
static const char *shopLocation;
static int shopSample(int u,int v){
 if(v<shopClip)v=shopClip;
 return shopRGB[mapArt[shopOffset+v*mapW+u]];
}
#include "geometry.h"
#include "store-draw.h"
#include "pallet.h"
#include "district.h"
#include "rooms.h"
static bool loadField(uint32_t id){
 if(!id)return false;
 if(mapId==id)return true;
 const struct LayoutEntry *entry=NULL;
 for(unsigned i=0;i<sizeof(storeMaps)/sizeof(*storeMaps);i++)
  if(storeMaps[i].id==id){entry=&storeMaps[i];break;}
 bool extension=!entry;
 if(extension)for(unsigned i=0;i<sizeof extensions/sizeof *extensions;i++)if(extensions[i].id==id){entry=extensions+i;break;}
 bool indoors=false; if(!entry)for(unsigned i=0;i<sizeof indoorLayouts/sizeof *indoorLayouts;i++)if(indoorLayouts[i].id==id){entry=indoorLayouts+i;indoors=true;break;}
 if(!entry)return false;
 FILE *f=fopen(indoors?ROOM_PATH:extension?DISTRICT_PATH:FIELD_PATH,"rb");if(!f)return false;
 if(fseek(f,entry->offset,SEEK_SET)){fclose(f);return false;}
 uint32_t record[3];
 while(fread(record,4,3,f)==3){
  if(!record[1]||record[1]>1800||!record[2]||record[2]>2560)break;
  if(record[1]*record[2]>1400000||record[0]!=id)break;
  int size=record[1]*record[2];
  if(id!=record[0]){if(fseek(f,768+size*3,SEEK_CUR))break;continue;}
  unsigned char pal[768];
  if(fread(pal,1,768,f)!=768)break;
  mapId=0;free(mapArt);mapArt=malloc(size*3);
  if(!mapArt||fread(mapArt,1,size*3,f)!=size*3)break;
  mapW=record[1];mapH=record[2];reliefZ=mapArt+size;roofArt=reliefZ+size;
  for(int i=0;i<256;i++)for(int l=0;l<4;l++){
   shopRGB[i]=(pal[3*i]<<16)|(pal[3*i+1]<<8)|pal[3*i+2];
   int c=fieldTint((pal[3*i]<<16)|(pal[3*i+1]<<8)|pal[3*i+2],l==3?256:148+l*45);
   tones[l][i]=((c>>8)&63488)|((c>>5)&2016)|((c>>3)&31);
  }
  shopLocation=entry->name;isInterior=indoors||id==0x928aa08||id==0x928a91c;mapId=id;palletGround();loadDistrict();break;
 }
 fclose(f);return mapId==id;
}
static int compareField(const uint16_t *p,int ox,int oy){
 int score=0;
 for(int y=4;y<156;y+=9)for(int x=5;x<234;x+=11){
  if((unsigned)(oy+y)>=mapH||(unsigned)(ox+x)>=mapW-1)continue;
  int k=(oy+y)*mapW+ox+x;
  int a=mapArt[k]!=mapArt[k+1],b=p[y*256+x]!=p[y*256+x+1];
  score+=a==b?(a?4:1):-3;
 }
 return score;
}
static bool alignField(const uint16_t *p,const uint8_t *ram){
 uint32_t id;int16_t pos[4];
 memcpy(&id,ram+0x70,4);memcpy(pos,ram+0x3288,8);
 if(!loadField(id))return false;
 int ox=16*(pos[0]-14),oy=16*(pos[1]-12)+8;
 if(ox< -240||ox>=mapW||oy< -160||oy>=mapH)return false;
 int best=-10000;
 for(int axis=0;axis<2;axis++)for(int i=axis?-16:0;i<=16;i++){
  int x=ox+(axis?0:i),y=oy+(axis?i:0);
  int score=compareField(p,x,y);
  if(score>best){best=score;fieldOX=x;fieldOY=y;}
 }
 for(int i=-16;i<0;i++){
  int score=compareField(p,ox+i,oy);
  if(score>best){best=score;fieldOX=ox+i;fieldOY=oy;}
 }
 return best>36;
}
static bool makeActors(const uint16_t *p){
 uint16_t colorMap[256]={0},balance[256]={0};
 int total=0,bad=0;
 for(int pass=0;pass<2;pass++)for(int y=0;y<160;y++)for(int x=0;x<240;x++){
  int X=fieldOX+x,Y=fieldOY+y;
  if((unsigned)X>=mapW||(unsigned)Y>=mapH){actor[y][x]=0;continue;}
  int k=mapArt[Y*mapW+X],c=p[256*y+x];
  if(!pass){
   if(!balance[k])colorMap[k]=c;
   balance[k]+=colorMap[k]==c?1:-1;
  }else{
   actor[y][x]=colorMap[k]!=c;
   bad+=actor[y][x];total++;
  }
 }
 return (unsigned)(fieldOY+80)<mapH&&(unsigned)(fieldOX+120)<mapW&&total>4000&&bad*100<total*16&&colorMap[mapArt[(fieldOY+80)*mapW+fieldOX+120]]!=0;
}
static void cottageAt(int tx,int ty,int type){
 hx=tx*16-fieldOX;hy=ty*16+66-fieldOY;variant=type;
 if(hx>=-108&&hx<272&&hy>=-12&&hy<255)house();
}
#include "drawforest.h"
#include "daylight.h"
static void fieldRender(uint16_t *out,const uint16_t *p){
 fieldFB=out;room=isInterior||mapId==0x9275504;variant=0;
 for(int j=0;j<160;j++)for(int i=0;i<240;i++){depths[j][i]=-1000;out[j*256+i]=0x1084;}
 if(room&&!isInterior){hx=-fieldOX;hy=143-fieldOY;interior();}
 else{
 int edge[240];for(int i=0;i<240;i++)edge[i]=160;
 int limit=mapH-fieldOY-80; if(isInterior&&limit<159)for(int i=0;i<240;i++)edge[i]=fminf(160,80+limit*382/(490-limit));
 for(int dy=158;dy>=-145;dy--){
  int wy=fieldOY+80+dy;
  if((unsigned)wy>=mapH)continue;
  int step=490-dy,fy=80+dy*382/step;
  for(int x=0;x<240;x++){
   int wx=fieldOX+120+(x-120)*step/490;
   if((unsigned)wx>=mapW)continue;
   int k=wy*mapW+wx,z=reliefZ[k]&62;
   int topY=fy-z*446/step;
   if(topY<0)topY=0;
   if(topY>=edge[x])continue;
   int light=atlasShadows?(z?reliefZ[k]>>6:2):3;
   for(int j=edge[x]-1;j>=topY;j--){
    int texel=roofArt[k],l=light;
    if((reliefZ[k]&1)&&z&&wy>=z){
     int row=(fy-j)*step/446;if(row<0)row=0;if(row>=z)row=z-1;
     texel=mapArt[k-row*mapW];l=row>=z-4?1:2;
    }
    out[j*256+x]=tones[l][texel];depths[j][x]=dy;
   }
   edge[x]=topY;
  }
 }
 if(isInterior)drawFurniture();else{
 drawStores();
 drawPallet();
 drawDistrict();
 if(mapId==0x928a7cc){cottageAt(31,15,0);cottageAt(30,23,0);}
 if(mapId==0x9218a3c){cottageAt(24,8,2);cottageAt(24,15,0);}
 if(mapId==0x92b8ff0)cottageAt(19,6,0);
 drawForest();
 if(atlasShadows)outdoorLight(out);
 }
 }
 // Preserve live sprites, positioning each connected silhouette by its feet.
 static uint16_t queue[38400];
 for(int y=0;y<160;y++)for(int x=0;x<240;x++){
  if(!actor[y][x])continue;
  int n=1,foot=y,low=x,high=x;queue[0]=y*240+x;actor[y][x]=0;
  for(int i=0;i<n;i++){
   int v=queue[i],a=v%240,b=v/240;
   if(b>foot)foot=b;
   if(a<low)low=a;
   if(a>high)high=a;
   for(int j=b-1;j<=b+1;j++)for(int k=a-1;k<=a+1;k++)if((unsigned)j<160&&(unsigned)k<240&&actor[j][k]){
    actor[j][k]=0;queue[n++]=240*j+k;
   }
  }
  if(n<6||n>2560)continue;
  int d=foot-80,base=80+382*d/(490-d);
  if(!room&&atlasShadows)actorLights(out,queue,n,low,high,y,foot);
  for(int i=0;i<n;i++){
   int a=queue[i]%240,b=queue[i]/240;
   int X=120+(a-120)*490/(490-d),Y=base-foot+b;
   if((unsigned)X>=240||(unsigned)Y>=160)continue;
   if(depths[Y][X]>d+5){
    // Use only the trainer cell even when a follower touches the player.
    int u=a-112,v=b-68;
    if(trainerReady&&(unsigned)u<16&&(unsigned)v<20&&trainerMask[v][u]){
     bool rim=!u||u==15||!v||v==19||!trainerMask[v][u-1]||
       !trainerMask[v][u+1]||!trainerMask[v-1][u]||!trainerMask[v+1][u];
     int bg=out[Y*256+X];
     out[Y*256+X]=rim?0xffff:((bg>>2)&0x39e7)+0xbdb7;
    }
    continue;
   }
   {
    int pixel=p[b*256+a];
    if(atlasShadows&&!room){
     int lit=channels[0][0][pixel>>11]|channels[0][1][(pixel>>5)&63]|channels[0][2][pixel&31];
     pixel=(pixel&lit)+(((pixel^lit)&0xf7de)>>1);
    }
    out[Y*256+X]=pixel;
    if(d>0&&X+1<240&&depths[Y][X+1]<=d+5)out[Y*256+X+1]=pixel;
   }
  }
 }
}
