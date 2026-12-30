#define main testMaps
#include "check.c"
#undef main
static Mon teleporter(int level){
 Mon m=createMon(63,level);
 for(int j=0;j<4;j++)m.pp[j]=0;
 m.move[0]=100;m.pp[0]=2;
 return m;
}
int main(void){
 remove(slots[0]);remove(slots[1]);assert(initGame());chooseStarter(0);
 party.count=2;party.slot[0]=teleporter(80);party.slot[1]=teleporter(60);
 int wins=party.wins,exp=party.slot[0].exp;
 startBattle(63,5);foe=teleporter(5);
 useMove(0);
 assert(phase==WALK&&pauseSteps==6&&party.slot[0].pp[0]==1&&foe.pp[0]==2);
 startBattle(63,5);foe=teleporter(5);
 assert(opponent()&&phase==WALK&&foe.pp[0]==1);
 startBattle(63,5);foe=teleporter(5);rival=0;
 useMove(0);
 assert(phase==COMMAND&&foe.pp[0]==1&&!party.slot[0].pp[0]);
 assert(!canStrike(party.slot,0)&&strstr(message[0],"failed"));
 format=1;party.slot[0]=teleporter(80);
 beginPair(-1,teleporter(5),teleporter(6));
 action(0);action(0);assert(active==1&&phase==COMMAND);
 action(0);action(0);
 assert(phase==WALK&&!paired&&!active&&party.slot[1].pp[0]==2);
 beginPair(0,teleporter(5),teleporter(6));
 action(0);action(0);action(0);action(0);
 assert(phase==COMMAND&&paired&&enemies[1].pp[0]==1);
 assert(party.wins==wins&&party.slot[0].exp==exp);
 puts("Teleport escape and trainer restrictions OK");
 return 0;
}
