#include <assert.h>
#define DATA "romfs/"
#define FIELD_PATH DATA "field.bin"
#define SAVE_DIR "/dev/shm/iceTestJourney"
#include "world.h"
static void slideFrom(int x,int y,int d,int targetX,int targetY){
 assert(moveMap(117,x,y,d,false));
 step(d);int frames=1;
 while(remain){
  if(frames==8)assert(!savePosition());
  step(d^1);assert(++frames<=120);
 }
 assert(current==117&&px==16*targetX+8&&py==16*targetY+8);
 assert(frames==8*(abs(targetX-x)+abs(targetY-y)));
 assert(fx==px-16*vx[d]&&fy==py-16*vy[d]);
}
int main(void){
 remove(slots[0]);remove(slots[1]);assert(initGame());
 phase=ROSTER;page=-1;
 slideFrom(13,3,2,14,3); // Stop at a boulder.
 slideFrom(14,3,1,14,13);
 slideFrom(14,13,0,14,3);
 slideFrom(14,3,3,13,3); // Walk off onto dry ground.
 slideFrom(20,9,3,18,9);
 slideFrom(18,9,2,20,9);
 slideFrom(17,14,0,17,10);
 slideFrom(17,10,1,17,14);
 assert(savePosition()&&home()&&restore()&&current==117&&px/16==17&&py/16==14);
 assert(moveMap(116,16,9,1,false)&&!breakIce()&&breakIce());
 assert(current==117&&slipperyIce(px/16,py/16)&&remain==0);
 step(2);while(remain)step(-1);
 assert(px/16==20&&py/16==9);
 assert(moveMap(117,13,3,3,false));step(3);while(remain)step(-1);assert(current==116);
 puts("Four slide directions, boulders, dry exits, cave fall, ladder and save passed");
}
