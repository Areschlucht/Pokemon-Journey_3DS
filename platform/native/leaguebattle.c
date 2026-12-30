// Exercise all required single battles using normal action resolution.
// Prepared party, direct positioning and healing before the Elite Four.
// No writes to enemy HP, victories, party PP or battle outcomes.
#define DATA "romfs/"
#define FIELD_PATH DATA "field.bin"
#define SAVE_DIR "/dev/shm/journey-leaguebattle"
#include "world.h"
#include <assert.h>
static int attack(void){
 int slot=-1,best=-1;
 for(int k=0;k<4;k++)if(canStrike(party.slot,k)){
  int id=party.slot[0].move[k];const struct Move*m=moves+id;
  int t=dex[foe.n].t1,u=dex[foe.n].t2;
  int score=m->power*typeFactor(m->type,t)*(t==u?2:typeFactor(m->type,u));
  if(hasType(party.slot,m->type))score=score*3/2;
  if(score>best){best=score;slot=k;}
 }
 return slot<0?0:slot;
}
int main(void){
 int bosses[]={250,314,315,316,317,318,320,319,310,311,312,313,338};
 int team[]={6,9,3,65,130,59};
 for(int branch=0;branch<3;branch++){
  remove(slots[0]);remove(slots[1]);assert(initGame());srand(731+branch);
  chooseStarter(branch);party.count=6;
  medicine[33]=4;medicine[32]=6;medicine[51]=2;
  for(int j=0;j<6;j++)party.slot[j]=createMon(team[j],70);
  int turns=0;
  for(int j=0;j<13;j++){
   int i=0;while(i<(int)(sizeof duels/sizeof *duels)&&duels[i].tid!=bosses[j])i++;
   assert(i<(int)(sizeof duels/sizeof *duels));
   const struct Sign*s=&people[i].text;
   assert(loadRoute(s->area));if(j<=8)healTeam();
   if(j==12)for(int k=0;k<6;k++){giveMedicine(33,k,0);giveMedicine(32,k,0);giveMedicine(51,k,0);}
   talk(i);while(page>=0)interact();
   while(phase!=WALK){
    assert(++turns<1000);
    if(phase==COMMAND){action(0);action(attack());}
    else{assert(phase==RESULT);action(0);}
   }
   if(!beaten(bosses[j]))fprintf(stderr,"Lost to %d branch %d in %d commands %s\n",bosses[j],branch,turns,message[0]);
   assert(beaten(bosses[j]));while(page>=0)interact();
   if(j>=8)assert(leagueDoor(s->area+1));
  }
  assert(moveMap(85,5,5,0,false));interact();assert(beaten(1001)&&savePosition());
  assert(restore()&&beaten(1001)&&badgeCount()==8);
  talk(personAt(5,4));while(page>=0)interact();
  assert(current==188&&beaten(1001)&&badgeCount()==8&&!beaten(338));
  for(int j=310;j<=313;j++)assert(!beaten(j));
  assert(savePosition()&&restore()&&current==188&&beaten(1001));
  for(int k=0;k<8;k++){
   int i=0;while(i<(int)(sizeof duels/sizeof *duels)&&duels[i].tid!=bosses[k])i++;
   assert(i<(int)(sizeof duels/sizeof *duels));
   assert(loadRoute(people[i].text.area));healTeam();
   int cash=vault.money;
   talk(i);assert(leaderOffer());renderGame();
   assert(acceptRematch()&&phase==COMMAND);
   while(phase!=WALK){
    assert(++turns<1500);
    if(phase==COMMAND){action(0);action(attack());}
    else{assert(phase==RESULT);action(0);}
   }
   assert(page<0&&vault.money==cash&&badgeCount()==8&&current==people[i].text.area);
  }
  printf("Starter branch %d, 13 victories plus 8 rematches, %d commands/results, Hall persisted\n",branch,turns);
  memset(victories,0,sizeof victories);page=-1;
 }
 return 0;
}
