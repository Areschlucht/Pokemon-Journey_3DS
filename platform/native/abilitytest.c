#include <assert.h>
#define DATA "romfs/"
#define FIELD_PATH DATA "field.bin"
#define SAVE_DIR "/dev/shm/abilitytest"
#include "world.h"
static void tryMove(int id){
 party.slot[0].move[0]=id;
 party.slot[0].pp[0]=5;
 strike(0,0);
}
int main(void){
 assert(initGame());chooseStarter(0);Mon*m=party.slot;
 *m=createMon(4,25);
 startBattle(37,25);tryMove(52);
 assert(foe.hp==maxhp(foe)&&fireCharge[1]);
 startBattle(54,25);assert(!fireCharge[1]);
 tryMove(153);assert(foe.hp==maxhp(foe)&&m->hp==maxhp(*m)&&m->pp[0]==4);
 startBattle(359,25);tryMove(45);assert(m->pp[0]==3);
 tryMove(14);assert(m->pp[0]==4);
 startBattle(100,25);tryMove(304);assert(foe.hp==maxhp(foe));
 *m=createMon(546,25);assert(priorityFor(m,45)==1&&priorityFor(m,33)==0);
 startBattle(359,25);tryMove(45);assert(changes[1][ATT]==0);
 *m=createMon(399,25);startBattle(7,25);tryMove(14);assert(changes[0][ATT]==4);
 party.count=2;party.slot[1]=createMon(111,25);format=1;
 beginPair(-1,createMon(7,25),createMon(7,25));
 m->move[0]=85;m->pp[0]=2;executeMove(0,(struct Order){MOVE,0,2});
 assert(changes[1][SPA]==1&&unit(2)->hp==maxhp(*unit(2)));
 beginPair(-1,createMon(359,25),createMon(359,25));
 m->move[0]=57;m->pp[0]=2;executeMove(0,(struct Order){MOVE,0,2});
 assert(!m->pp[0]);
 puts("Flash Fire, Damp, Pressure, Soundproof, Prankster, Simple and Lightning Rod passed");
}
