#define main testMaps
#include "check.c"
#undef main
int main(void){
 remove(slots[0]);remove(slots[1]);assert(initGame());chooseStarter(0);
 page=-1;phase=ROSTER;
 assert(moveMap(194,35,20,0,false));go(0);assert(current==309);
 assert(moveMap(309,18,14,0,false));go(0);assert(current==309);
 assert(moveMap(309,14,13,0,false)&&ventFacing());interact();
 assert(savePosition());victories[125]=0;assert(restore()&&beaten(1005));
 px=8*16+8;py=5*16+8;assert(savePosition());assert(restore()&&current==309&&px/16==14&&py/16==20);
 phase=ROSTER;assert(moveMap(309,18,14,0,false));go(0);assert(current==47);
 go(0);assert(current==309);
 for(int i=0;i<3;i++){
  assert(moveMap(51,1+i,5,1,false));go(1);
  assert(current==((int[]){47,48,50})[i]);go(0);assert(current==51);
  assert(liftExit(i));assert(current==((int[]){47,48,50})[i]);
 }
 puts("Celadon entrance, switch persistence, return, lift exits and reentry passed");
}
