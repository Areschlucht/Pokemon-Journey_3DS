#define main testMaps
#include "check.c"
#undef main
int main(void){
 remove(slots[0]);remove(slots[1]);assert(initGame());chooseStarter(0);
 struct Save old={.magic=0x4a4e0104,.generation=1,.area=current,.x=px/16,.y=py/16,.team=party};
 old.wins[1]=64;
 unsigned sum=0;for(int i=0;i<484;i++)sum=sum*31+((unsigned char*)&old)[i];
 memcpy(&old.storage,&sum,4);FILE*f=fopen(slots[1],"wb");assert(f);fwrite(&old,1,488,f);fclose(f);
 assert(restore()&&beaten(14)&&vault.money==3000&&!vault.count);
 assert(!deposit(0));
 openDesk(BUY);transact(0);assert(party.balls==6&&vault.money==2400);transact(1);assert(vault.money==1700);
 flipDesk();transact(1);assert(vault.money==2050&&party.potions==3);
 for(int i=1;i<6;i++)party.slot[i]=createMon(4,8);
 party.count=6;party.balls=100;
 startBattle(16,3);foe.hp=1;while(phase==COMMAND&&party.balls){healTeam();toss();}
 assert(vault.count==1&&party.count==6&&vault.box[0].n==16);
 action(0);format=1;beginPair(-1,createMon(16,3),createMon(16,3));enemies[1]=(Mon){0};enemies[0].hp=1;
 for(int k=0;k<50&&phase!=RESULT;k++){healTeam();action(1);action(0);}
 assert(vault.count==2&&party.count==6);action(0);
 openDesk(WITHDRAW);transact(0);assert(desk==REPLACE);transact(0);assert(party.slot[0].n==16&&vault.box[0].n==1);
 openDesk(DEPOSIT);transact(0);assert(party.count==5&&vault.count==3);flipDesk();transact(0);assert(party.count==6&&vault.count==2);
 while(roomForCatch())receiveCatch(createMon(7,15));
 assert(!deposit(1)&&vault.count==420);startBattle(16,3);int balls=party.balls;toss();assert(party.balls==balls);
 panel(WALK);openDesk(WITHDRAW);turnPage(-1);assert(pcPage==69);renderGame();deskBack();
 assert(savePosition());vault.money=10;assert(savePosition());memset(&vault,0,sizeof vault);
 f=fopen(slots[1],"wb");fclose(f);assert(restore()&&vault.count==420&&vault.money==2050);
 puts("Legacy migration, trade, PC, capture, full storage and rollback passed");
}
