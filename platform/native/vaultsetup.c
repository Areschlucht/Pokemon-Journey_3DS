#include <assert.h>
#define DATA "romfs/"
#define FIELD_PATH DATA "field.bin"
#define SAVE_DIR "/dev/shm/vaulttrial/Azahar/sdmc/3ds/JourneyNative"
#include "world.h"
void go(int d){step(d);while(remain)step(-1);renderGame();}
int main(){
 remove(slots[0]);remove(slots[1]);
 assert(initGame());go(0);go(0);assert(py==312);go(0);assert(mapId==0x9275504);
 fieldEnabled=true;renderGame();assert(savePosition());go(1);assert(current==STARTCITY&&py==312);
 assert(savePosition());assert(restore()&&current==STARTCITY);
 FILE*f=fopen(slots[0],"wb");fclose(f);assert(restore()&&mapId==0x9275504);go(1);
 const struct Area*a=areas+STARTCITY;
 for(int i=a->start;i<a->start+a->count;i++){
  const struct Link*l=links+i;
  if(l->type)continue;
  assert(moveMap(STARTCITY,l->x,l->y+1,0,false));go(0);assert(current==l->target);go(1);assert(current==STARTCITY);
 }
 int transitions=0;
 for(int x=0;x<a->w;x++)if(moveMap(STARTCITY,x,a->h-1,1,false)&&travel(1)){
  int k=current;printf("South %d to %s\n",x,areas[k].name);assert(travel(0)&&current==STARTCITY);transitions++;
 }
 assert(transitions);
 assert(moveMap(STARTCITY,21,22,0,false));interact();assert(page==87);renderGame();interact();assert(page<0);
 for(unsigned i=0;i<sizeof pages/sizeof *pages;i++){page=i;dialogue();}page=-1;
 for(int i=0;i<AREAS;i++){assert(loadRoute(i));px=fx=mapW/2;py=fy=mapH/2;renderGame();}
 printf("%d loaded\n",AREAS);
}
