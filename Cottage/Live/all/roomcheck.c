#include <stdbool.h>
#include <assert.h>
static bool atlasShadows=true;
#define FIELD_PATH "/dev/shm/forest.bin"
#define DISTRICT_PATH "/dev/shm/district.bin"
#define ROOM_PATH "/dev/shm/rooms.bin"
#include "field.h"
int main(void){
 static uint16_t p[40960],dst[40960];
 for(unsigned i=0;i<sizeof indoorLayouts/sizeof *indoorLayouts;i++){
  assert(loadField(indoorLayouts[i].id)&&isInterior);
  static uint8_t ram[0x4000];
  int16_t pos[]={14+(mapW/2-120)/16,12+(mapH/2-88)/16,0,0};
  memcpy(ram+0x70,&mapId,4);memcpy(ram+0x3288,pos,8);
  int ox=16*(pos[0]-14),oy=16*(pos[1]-12)+8;
  memset(p,0,sizeof p);
  for(int y=0;y<160;y++)for(int x=0;x<240;x++)
   if((unsigned)(x+ox)<mapW&&(unsigned)(y+oy)<mapH)p[y*256+x]=1+mapArt[(y+oy)*mapW+x+ox];
  for(int y=65;y<85;y++)for(int x=114;x<126;x++)p[y*256+x]=65535;
  assert(alignField(p,ram)&&fieldOX==ox&&fieldOY==oy&&makeActors(p)&&actor[75][120]);
  fieldRender(dst,p);
  memset(actor,0,sizeof actor);
  for(int j=0;j<5;j++){
   fieldOX=mapW/2-120+(j==1?-50:j==2?50:0);
   fieldOY=mapH/2-80+(j==3?40:j==4?-40:0);
   atlasShadows=j!=2;
   fieldRender(dst,p);
   if(!j){char path[80];sprintf(path,"/dev/shm/room%d.rgb",i);FILE*f=fopen(path,"wb");fwrite(dst,2,40960,f);fclose(f);}
  }
 }
}
