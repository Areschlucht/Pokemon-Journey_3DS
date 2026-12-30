#define main testMaps
#include "check.c"
#undef main
int main(void){
 remove(slots[0]);remove(slots[1]);assert(initGame());chooseStarter(0);
 party.count=3;party.slot[0]=createMon(1,80);party.slot[1]=createMon(4,80);party.slot[2]=createMon(7,80);
 int found=0;
 for(int y=0;y<areas[207].h&&!found;y++)for(int x=0;x<areas[207].w&&!found;x++){
  int i=y*areas[207].w+x;
  if((grass[wild[207].offset+i/8]&(1<<(i%8)))&&moveMap(207,x,y,0,false))found=1;
 }
 assert(found);
 for(format=1;format<=2;format++){
  for(int j=0;j<500&&phase==WALK;j++)encounter();
  assert(phase==COMMAND&&paired&&rival<0&&unit(2)->hp&&unit(3)->hp);
  action(3);assert(phase==WALK&&!paired);
 }
 format=2;challenge(263);assert(guestId!=duels[263].tid);
 enemies[0].hp=enemies[1].hp=0;finishRound();action(0);
 while(page>=0)interact();
 format=0;
 int pairs=0;
 for(unsigned i=0;i<sizeof duels/sizeof *duels;i++)if(duels[i].pair&&!beaten(duels[i].tid)){
  talk(i);while(page>=0)interact();assert(paired&&phase==COMMAND);
  assert(unit(2)->hp&&unit(3)->hp);renderGame();
  action(3);assert(phase==COMMAND);
  int balls=party.balls;action(1);action(0);assert(balls==party.balls);
  for(int j=0;j<2;j++){enemies[j].hp=0;}
  finishRound();assert(phase==RESULT);action(0);assert(beaten(duels[i].tid));while(page>=0)interact();pairs++;
 }
 assert(pairs==15);
 format=1;
 Mon w=createMon(16,25);
 beginPair(-1,w,w);
 int hp=unit(1)->hp;
 party.slot[0].move[0]=57;party.slot[0].pp[0]=2;
 assert(maskFor(0,57,2)==14&&maskFor(0,75,2)==12);
 executeMove(0,(struct Order){MOVE,0,2});
 assert(unit(0)->pp[0]==1&&unit(1)->hp<hp&&enemies[0].hp<w.hp&&enemies[1].hp<w.hp);
 healTeam();w=createMon(16,65);beginPair(-1,w,w);
 unit(0)->move[0]=33;unit(1)->move[0]=33;
 unit(0)->pp[0]=unit(1)->pp[0]=20;
 action(0);action(0);assert(phase==TARGET);renderGame();action(1);
 assert(active==1&&phase==COMMAND);action(0);action(0);action(0);
 assert(active==0&&phase==COMMAND&&unit(0)->pp[0]==19&&unit(1)->pp[0]==19);
 action(1);int balls=party.balls;action(0);assert(party.balls==balls);
 enemies[0]=(Mon){0};enemies[1]=w;enemies[1].hp=1;
 party.balls=50;
 for(int k=0;k<15&&phase!=RESULT;k++){healTeam();action(1);action(0);}
 assert(phase==RESULT&&party.count==4);action(0);
 format=2;party.count=1;healTeam();w=createMon(16,65);beginPair(-1,w,w);
 Mon guestBefore=guest;action(0);action(0);action(1);
 assert(memcmp(&guestBefore,&guest,sizeof guest)!=0);
 assert(party.count==1&&active==0);action(3);
 assert(phase==WALK&&savePosition());format=0;assert(restore()&&format==2);
 format=1;party.count=3;healTeam();beginPair(-1,w,w);
 int old=party.slot[2].n;action(2);action(2);assert(active==1);action(2);action(2);assert(phase==SWITCH);panel(COMMAND);action(0);action(0);action(0);assert(unit(0)->n==old);
 unit(0)->hp=0;finishRound();assert(unit(0)->hp>0);
 enemies[0]=(Mon){0};assert(maskFor(0,33,2)==8);
 assert(moves[98].priority==1&&moves[57].target==5);
 clearStages(0);beginPair(-1,w,w);unit(0)->move[0]=469;unit(0)->pp[0]=3;executeMove(0,(struct Order){MOVE,0,0});
 assert(wide[0]);unit(2)->move[0]=57;unit(2)->pp[0]=5;int before=unit(0)->hp;executeMove(2,(struct Order){MOVE,0,0});assert(unit(0)->hp==before);
 printf("%d paired teams, targeting, spread, capture and partner OK\n",pairs);
}
