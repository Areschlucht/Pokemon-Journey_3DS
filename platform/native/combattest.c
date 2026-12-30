#define main testMaps
#include "check.c"
#undef main
int main(void){
 remove(slots[0]);remove(slots[1]);assert(initGame());
 for(int i=0;i<STARTERS;i++){
  memset(&party,0,sizeof party);phase=CHOOSE;cursor=i;renderGame();action(i);assert(goodTeam(&party));
  startBattle(16,3);renderGame();action(0);renderGame();action(firstMove(party.slot));assert(goodTeam(&party));
 }
 for(int n=1;n<1550;n++)if(dex[n].hp){
  healTeam();startBattle(n,4);renderGame();opponent();assert(goodTeam(&party));
 }
 panel(WALK);healTeam();
 int found=0;
 for(int y=0;y<areas[207].h&&!found;y++)for(int x=0;x<areas[207].w&&!found;x++){
  int i=y*areas[207].w+x;
  if((grass[wild[207].offset+i/8]&(1<<(i%8)))&&moveMap(207,x,y,0,false))found=1;
 }
 assert(found);for(int i=0;i<500&&phase==WALK;i++)encounter();assert(phase==COMMAND);
 party.balls=100;foe.hp=1;while(phase==COMMAND&&party.balls){healTeam();toss();}
 assert(party.count==2);action(0);panel(ROSTER);action(1);assert(phase==WALK);
 for(int i=0;i<ITEMS;i++)pickup(i);
 struct Team t=party;assert(savePosition());memset(&party,0,sizeof party);assert(restore());assert(!memcmp(&party,&t,sizeof t));
 healTeam();startBattle(16,3);foe.hp=1;party.slot[0]=createMon(1,5);party.slot[0].exp=nextLevel(party.slot)-1;int wins=party.wins;
 for(int j=0;j<5&&phase==COMMAND;j++)useMove(0);assert(party.wins==wins+1&&party.slot[0].level==6);
 action(0);startBattle(16,3);action(1);party.slot[0].hp=1;int pots=party.potions;action(1);assert(party.potions==pots-1&&party.slot[0].hp>1);action(3);assert(phase==WALK);
 puts("party, wild encounters, capture and reload OK");
 return 0;
}
