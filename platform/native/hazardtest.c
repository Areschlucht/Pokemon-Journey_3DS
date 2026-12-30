#define main testMaps
#include "check.c"
#undef main
int main(void){
 remove(slots[0]);remove(slots[1]);assert(initGame());chooseStarter(0);
 page=-1;phase=ROSTER;
 assert(moveMap(64,5,6,0,false)&&mansionSwitch());
 assert(solid[25*38+27]&3);
 interact();assert(beaten(1004)&&!(solid[25*38+27]&3));
 assert(savePosition());victories[125]=0;assert(restore()&&beaten(1004));
 assert(moveMap(64,26,27,3,false));go(3);assert(current==67);
 go(1);go(0);assert(current==64);
 int count=0;
 for(int y=0;y<20;y++)for(int x=0;x<20;x++)if(thinIce(x,y)){
  assert(moveMap(116,x,y,0,false));
  assert(!breakIce()&&cracks==thinIce(x,y));
  phase=WALK;renderGame();phase=ROSTER;
  assert(breakIce()&&current==117&&px/16==x+2&&py/16==y&&!cracks);
  count++;
 }
 assert(count==9);
 puts("Mansion switch, save, basement return and nine ice landings passed");
}
