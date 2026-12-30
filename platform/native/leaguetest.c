#define main testMaps
#include "check.c"
#undef main
int main(void){
 remove(slots[0]);remove(slots[1]);assert(initGame());
 assert(moveMap(256,6,4,0,false));chooseStarter(0);
 assert(page==WELCOME_PAGE&&facingPerson()>=0);interact();
 assert(moveMap(293,1,11,0,false));assert(binFacing()==0);
 firstBin=0;interact();assert(nextBin==1||nextBin==5);
 interact();checkBin(nextBin);assert(beaten(1000)&&!(solid[71]&3));interact();
 assert(savePosition());memset(victories,0,sizeof victories);assert(home()&&restore()&&beaten(1000)&&!(solid[71]&3));
 assert(loadRoute(333)&&!leagueDoor(80));interact();
 for(int i=314;i<=320;i++)victories[i/8]|=1<<(i%8);
 victories[250/8]|=1<<(250%8);assert(leagueDoor(80));
 for(int i=80;i<=84;i++){
  assert(loadRoute(i)&&!leagueDoor(i+1));interact();
  int t=i==84?338:i+230;victories[t/8]|=1<<(t%8);assert(leagueDoor(i+1));
 }
 assert(moveMap(85,5,5,0,false));interact();assert(beaten(1001));
 assert(savePosition());memset(victories,0,sizeof victories);assert(home()&&restore()&&beaten(1001));
 Mon m=createMon(133,40);clearConditions();
 assert(inflict(&m,0,ASLEEP,95)&&blockedMove(0,33)&&catchOdds(0,20)==50);
 swapCondition(0,1);assert(!condition(0)->kind);
 assert(inflict(&m,0,TOXIC_POISON,92));int hp=m.hp;
 residual(&m,0);residual(&m,0);assert(m.hp==hp-maxhp(m)/16-maxhp(m)*2/16);
 paired=true;clearConditions();assert(inflict(&m,2,PARALYZED,86));
 assert(combatSpeed(2,80)==40&&combatSpeed(3,80)==80);
 puts("Lab, switches, restore, League locks and conditions passed");
 return 0;
}
