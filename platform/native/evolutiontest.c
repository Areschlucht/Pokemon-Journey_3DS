#define main testMaps
#include "check.c"
#undef main
static int findRow(int id){
 int w[ITEMS],q[ITEMS],n=bagItems(w,q);
 for(int j=0;j<n;j++)if(loot[w[j]].id==id){bagPage=j/6;return j%6;}
 return -1;
}
int main(void){
 remove(slots[0]);remove(slots[1]);assert(initGame());chooseStarter(0);
 for(unsigned i=0;i<sizeof stones/sizeof *stones;i++){
  struct StoneRule s=stones[i];
  lessonCount=0;Mon*m=party.slot;*m=createMon(s.from,24);m->hp-=2;
  int k=resource(s.item);vault.money=2100;openDesk(BUY);stoneShop=true;transact(k-1);deskBack();
  assert(!vault.money&&ownedResource(s.item)==1);
  openBag();int r=findRow(s.item);assert(r>=0);chooseItem(r);assert(acceptsRow(0));chooseItem(0);
  assert(!bag&&m->n==s.to&&m->hp==maxhp(*m)-2&&goodTeam(&party)&&!ownedResource(s.item));
  while(lessonCount)resolveLesson(4);
  panel(ROSTER);renderGame();
 }
 party.slot[0]=createMon(1,15);medicine[1]=1;
 assert(!evolveItem(211,0)&&medicine[1]==1);
 for(int j=0;j<ITEMS;j++)if(loot[j].id==102){pickup(j);break;}
 assert(ownedResource(102)==1&&evolveItem(102,0)&&party.slot[0].n==2&&party.slot[0].level==16);
 while(lessonCount)resolveLesson(4);
 assert(!ownedResource(102)&&savePosition());
 memset(medicine,0,sizeof medicine);assert(restore()&&medicine[1]==1&&!ownedResource(102));
 printf("%zu stone branches, purchases, compatibility, candy evolution and save passed\n",sizeof stones/sizeof *stones);
}
