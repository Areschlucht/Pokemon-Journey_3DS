#include <assert.h>
#define DATA "romfs/"
#define FIELD_PATH DATA "field.bin"
#define SAVE_DIR "/dev/shm/effecttest"
#include "world.h"
int main(void){
 assert(initGame());chooseStarter(0);
 Mon*m=party.slot;*m=createMon(1,40);startBattle(7,40);
 int hp=maxhp(*m);m->hp=1;m->move[0]=202;m->pp[0]=3;strike(0,0);
 assert(m->hp>1&&m->hp<=hp&&m->pp[0]==2);
 m->move[0]=105;assert(canStrike(m,0));strike(0,0);assert(m->hp>=hp/2);
 startBattle(7,40);int old=foe.hp;
 m->move[0]=69;strike(0,0);assert(old-foe.hp==40);
 m->move[0]=24;m->pp[0]=5;strike(0,0);assert(m->pp[0]==4&&strstr(message[0],"x2"));
 foe.hp=1;m->move[0]=206;strike(0,0);assert(foe.hp==1);
 party.count=2;party.slot[1]=createMon(4,5);
 startBattle(7,40);m->hp=1;m->move[0]=38;assert(resolveStrike(0,0));
 assert(!party.slot[1].hp&&party.slot[0].hp&&phase==COMMAND);
 foe.hp=1;foe.move[0]=38;foe.pp[0]=3;party.slot[0]=createMon(7,80);
 assert(resolveStrike(1,0)&&phase==RESULT);
 action(0);beginPair(-1,createMon(7,20),createMon(7,20));
 unit(0)->hp=1;unit(0)->move[0]=105;unit(0)->pp[0]=3;
 executeMove(0,(struct Order){MOVE,0,2});assert(unit(0)->hp>1&&unit(2)->hp==maxhp(*unit(2)));
 puts("HP, multi-hit, recoil knockouts, double recovery OK");
}
