#include <assert.h>
#define DATA "romfs/"
#define FIELD_PATH DATA "field.bin"
#define SAVE_DIR "/dev/shm/teammovetest"
#include "world.h"
static void cast(int id){
 party.slot[0].move[0]=id;party.slot[0].pp[0]=2;
 assert(canStrike(party.slot,0));strike(0,0);
 assert(party.slot[0].pp[0]==1);
}
int main(void){
 chooseStarter(0);startBattle(7,5);cast(115);
 assert(screenDamage(0,1,18)==9&&screenDamage(1,1,18)==18);
 cast(366);assert(effectiveSpeed(0,70)==140);
 for(int i=0;i<4;i++)tickTeamTurns();
 assert(effectiveSpeed(0,70)==70&&screenDamage(0,1,18)==9);
 tickTeamTurns();assert(screenDamage(0,1,18)==18);
 cast(187);assert(changes[0][ATT]==6);
 cast(384);assert(changes[1][ATT]==6&&changes[0][ATT]==0);
 cast(114);assert(!changes[1][ATT]);cast(322);assert(changes[0][SPD]==1);
 party.count=2;party.slot[1]=createMon(4,5);party.slot[1].hp=1;
 beginPair(-1,createMon(7,5),createMon(4,5));
 party.slot[0].move[0]=719;party.slot[0].pp[0]=1;
 executeMove(0,(struct Order){MOVE,0,2});assert(party.slot[1].hp>1);
 conditions[1].kind=BURNED;party.slot[0].move[0]=215;party.slot[0].pp[0]=1;
 executeMove(0,(struct Order){MOVE,0,2});assert(!conditions[1].kind);
 puts("Team moves passed.");
}
