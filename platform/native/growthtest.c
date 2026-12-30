#define main testMaps
#include "check.c"
#undef main
int main(void){
 remove(slots[0]);remove(slots[1]);assert(initGame());chooseStarter(0);
 int caps[]={1000000,600000,1640000,1059860,800000,1250000};
 for(int c=0;c<6;c++){
  assert(threshold(c,100)==caps[c]);
  for(int l=1;l<100;l++)assert(threshold(c,l)<threshold(c,l+1));
 }
 int count=0;
 for(int n=1;n<1550;n++)if(growth[n].target){
  struct Growth g=growth[n];
  assert(g.level>1);
  Mon*m=party.slot;*m=createMon(n,g.level-1);
  m->hp-=2;
  assert(!gainExp(m,nextLevel(m)-1)&&m->n==n);
  assert(gainExp(m,1)&&m->n==g.target&&m->hp==maxhp(*m)-2);
  assert(goodTeam(&party));panel(ROSTER);renderGame();count++;
 }
 assert(count==222);
 Mon*m=party.slot;*m=createMon(1,15);m->exp=nextLevel(m)-1;
 startBattle(16,3);winFight();assert(m->n==2&&m->level==16);
 action(0);assert(savePosition());Mon backup=*m;memset(m,0,sizeof *m);
 assert(restore()&&!memcmp(&backup,m,sizeof backup));
 assert(gainExp(m,threshold(3,32)-threshold(3,16))&&m->n==3);
 assert(!gainExp(m,1100000)&&m->level==100&&!m->exp);
 puts("growth tests passed");
 return 0;
}
