#define main testMaps
#include "check.c"
#undef main
int main(void){
 remove(slots[0]);remove(slots[1]);assert(initGame());chooseStarter(0);
 for(int i=0;i<8;i++)applyStages(0,108);
 assert(hitRate(1,100)==33&&hitRate(0,100)==100);
 applyStages(0,14);assert(changes[0][ATT]==2);
 clearStages(0);clearStages(1);
 struct Save legacy={.magic=0x4a4e0103,.generation=1,.area=current,.x=px/16,.y=py/16,.team=party};
 unsigned sum=0;for(int i=0;i<356;i++)sum=sum*31+((unsigned char*)&legacy)[i];
 memcpy(legacy.wins,&sum,4);FILE*f=fopen(slots[1],"wb");assert(f);fwrite(&legacy,1,360,f);fclose(f);
 memset(&party,0,sizeof party);assert(restore()&&party.count==1&&!beaten(14));
 int total=0,sighted=0,enemies=0;
 for(unsigned i=0;i<sizeof people/sizeof *people;i++){
  const struct Duel*d=duels+i;
  if(!d->tid||d->pair)continue;
  const struct Person*p=people+i;
  bool facing=false;
  for(int k=0;k<4;k++){int dirn=(p->face+k)%4;if(moveMap(p->text.area,p->text.x+vx[dirn],p->text.y+vy[dirn],dirn^1,false)&&facingPerson()==(int)i){facing=true;break;}}
  if(facing&&spotted()&&pending==(int)i)sighted++;
  if(!facing)printf("no adjacent tile for %d\n",d->tid);
  talk(i);assert(pending==(int)i);renderGame();
  while(page>=0)interact();
  assert(rival==(int)i&&phase==COMMAND);
  action(3);assert(phase==COMMAND);
  int balls=party.balls;action(1);action(0);assert(party.balls==balls);panel(COMMAND);
  const struct Rival*r=rosterFor(d->tid);
  for(int j=0;j<r->count;j++){
   assert(phase==COMMAND&&foe.n==r->team[j].n&&dex[foe.n].hp);
   party.slot[0]=createMon(1,100);renderGame();opponent();assert(rival==(int)i);
   foe.hp=0;winFight();assert(phase==RESULT);action(0);enemies++;
  }
  assert(beaten(d->tid)&&phase==WALK&&page==d->after);
  while(page>=0)interact();
  talk(i);assert(pending<0&&((page>=d->after&&page<d->end)||(d->tid<=320&&page==leaderLines[d->tid].second)));while(page>=0)interact();
  total++;
 }
 assert(total==364&&savePosition());memset(victories,0,sizeof victories);assert(restore());assert(badgeCount()==8);
 for(unsigned i=0;i<sizeof duels/sizeof *duels;i++)if(duels[i].tid&&!duels[i].pair)assert(beaten(duels[i].tid));
 printf("%d trainers %d opponents %d sight triggers\n",total,enemies,sighted);
 return 0;
}
