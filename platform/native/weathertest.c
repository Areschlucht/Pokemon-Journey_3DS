#define main testMaps
#include "check.c"
#undef main
int main(void){
 assert(initGame());chooseStarter(0);
 party.slot[0]=createMon(43,50);
 startBattle(449,50);
 assert(climate==SAND&&weatherTurns==5);
 int h=party.slot[0].hp,f=foe.hp;
 endSingle();assert(party.slot[0].hp==h-h/16&&foe.hp==f&&weatherTurns==4);
 Mon*m=party.slot;m->move[0]=241;m->pp[0]=5;
 assert(canStrike(m,0));strike(0,0);
 assert(climate==SUN&&combatSpeed(0,100)==200&&m->pp[0]==4);
 for(int j=0;j<5;j++)endSingle();
 assert(!climate&&combatSpeed(0,100)==100);
 startBattle(459,50);assert(climate==SNOW);
 startBattle(116,50);assert(!climate);
 m->move[0]=240;strike(0,0);assert(combatSpeed(1,100)==200);
 m->move[0]=311;strike(0,0);assert(foe.hp<maxhp(foe)&&moves[311].type==1);
 paired=true;enemies[0]=foe;enemies[1]=foe;party.slot[1]=foe;party.count=2;
 m->move[0]=258;int pp=m->pp[0];
 executeMove(0,(struct Order){MOVE,0,2});
 assert(climate==HAIL&&weatherTurns==5&&m->pp[0]==pp-1);
 puts("Battle weather, countdown, damage, speed, Weather Ball and double battle PP passed");
}
