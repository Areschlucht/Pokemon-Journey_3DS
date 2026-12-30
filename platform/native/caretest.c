#define main testMaps
#include "check.c"
#undef main
int main(void){
 remove(slots[0]);remove(slots[1]);assert(initGame());chooseStarter(0);
 party.slot[0]=createMon(133,55);
 pickup(1);assert(medicine[43]==1);
 assert(savePosition());
 struct Save s;assert(readSlot(generation&1,&s));
 size_t len=(unsigned char*)s.ailments-(unsigned char*)&s;
 s.magic=0x4a4e0105;
 unsigned sum=0;for(size_t i=0;i<len;i++)sum=sum*31+((unsigned char*)&s)[i];
 FILE*f=fopen(slots[generation&1],"wb");assert(f);fwrite(&s,1,len,f);fwrite(&sum,4,1,f);fclose(f);
 medicine[43]=0;assert(restore()&&medicine[43]==1);
 assert(inflict(party.slot,0,TOXIC_POISON,92));
 startBattle(16,3);assert(condition(0)->kind==TOXIC_POISON);
 assert(inflict(&foe,1,ASLEEP,95));catchWithStatus(foe,1);action(0);
 assert(conditions[1].kind==ASLEEP);
 panel(ROSTER);switchTo(1);assert(conditions[0].kind==ASLEEP);
 assert(savePosition());healTeam();assert(restore()&&conditions[0].kind==ASLEEP);
 assert(!giveMedicine(43,0,0)&&medicine[43]==1);
 assert(giveMedicine(43,1,0)&&medicine[43]==0);
 assert(deposit(0)&&conditions[0].kind==0&&withdraw(0,0)&&conditions[1].kind==0);
 party.slot[1].hp=0;medicine[33]=1;assert(giveMedicine(33,1,0));
 medicine[49]=1;party.slot[0].pp[0]=0;
 openBag();int a[ITEMS],b[ITEMS],n=bagItems(a,b);
 for(int i=0;i<n;i++)if(loot[a[i]].id==49){bagPage=i/6;chooseItem(i%6);break;}
 assert(selectedItem==49);chooseItem(0);assert(recipient==0);renderGame();chooseItem(0);
 assert(!medicine[49]&&party.slot[0].pp[0]);bag=false;
 vault.money=5000;openDesk(BUY);transact(4);assert(vault.money==3800&&medicine[48]==1);deskBack();
 format=1;beginPair(-1,createMon(16,2),createMon(16,2));
 conditions[0].kind=conditions[1].kind=BURNED;
 action(1);action(4);assert(active==1);action(1);action(4);
 assert(phase==SUPPLY&&active==1&&medicine[48]==1);
 party.slot[1].hp=1;action(1);assert(!medicine[48]&&!conditions[0].kind);
 assert(savePosition());medicine[43]=99;assert(restore()&&!medicine[43]);
 puts("League migration, persistent ailments, PC, medicine, PP, shop, double reservation passed");
}
