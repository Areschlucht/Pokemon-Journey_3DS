#define main testMaps
#include "check.c"
#undef main
int main(void){
 remove(slots[0]);remove(slots[1]);assert(initGame());
 for(int i=0;i<3;i++){
  chooseStarter(i);
  const struct Rival*r=rosterFor(338);
  assert(r->count==6&&r->team[5].n==((int[]){6,9,3})[i]);
  assert(savePosition());memset(victories,0,sizeof victories);
  assert(restore()&&rosterFor(338)==r);
 }
 assert(moveMap(9,32,5,1,false));go(1);go(1);assert(current==9&&py/16==7);
 assert(!sailTo(1));victories[125]|=2;
 for(int i=1;i<10;i++){
  sailing=true;destination=i;renderGame();
  assert(sailTo(i)&&!sailing&&portIndex()==i);
  go(0);go(0);assert(portIndex()==-1);int town=current;
  for(int d=0;d<6&&current==town;d++)go(1);
  assert(portIndex()==i);assert(sailTo(0));
 }
 puts("Champion variants, save, dock, ferry and all nine island exits passed");
 Mon a=createMon(25,60),b=createMon(92,30);char line[48];
 assert(ability(&a)==9&&ability(&b)==26&&makesContact[33]&&!makesContact[89]);
 assert(abilityPower(65,13,40,true,false)==60&&abilityPower(65,13,40,false,false)==40);
 assert(abilityPower(66,11,40,true,false)==60&&abilityPower(67,12,40,true,false)==60);
 a.move[0]=89;int hp=b.hp;impact(&a,&b,0,1,0,false,line);assert(b.hp==hp);
 b=createMon(74,5);assert(ability(&b)==69||ability(&b)==5);
 for(int n=1;n<1550;n++)if(primaryAbility[n]==5&&dex[n].hp&&!hasType(&(Mon){.n=n},3)){b=createMon(n,5);break;}
 assert(ability(&b)==5);impact(&a,&b,0,1,0,false,line);assert(b.hp==1);
 for(int n=1;n<1550;n++)if(primaryAbility[n]==22){startBattle(n,10);break;}
 assert(changes[0][ATT]==-1);
 paired=true;clearConditions();enemies[0]=foe;enemies[1]=createMon(1,10);
 party.slot[1]=createMon(1,10);party.count=2;clearStages(0);clearStages(1);onEntry(2);
 assert(changes[0][ATT]==-1&&changes[1][ATT]==-1);
 puts("Starter powers, contact flags, Levitate, Sturdy and Intimidate passed");
 return 0;
}
