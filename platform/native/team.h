#include "dex.h"
enum Ailment { CLEAR_HP, ASLEEP, PARALYZED, BURNED, POISONED, TOXIC_POISON, FROZEN };
struct Condition {int kind,turns;};
static struct Condition conditions[9];

static const char*ailmentLabel(int kind){
 static const char*names[]={"","SLP","PAR","BRN","PSN","TOX","FRZ"};
 return names[kind];
}
#include "weather.h"
static void resetOpponents(void){
 climate=FAIR;weatherTurns=0;
 memset(conditions+6,0,3*sizeof *conditions);
 for(int i=0;i<6;i++)if(conditions[i].kind==TOXIC_POISON)conditions[i].turns=0;
}
typedef struct {int n,level,hp,exp,move[4],pp[4];} Mon;
struct Team{int count,balls,potions,wins;Mon slot[6];};
static struct Team party;
static int maxhp(Mon m){return (2*dex[m.n].hp+15)*m.level/100+m.level+10;}
static int battleStat(int value,int level){return (2*value+15)*level/100+5;}
static void learnMove(Mon*m,int id){
 int i=0;
 while(i<4&&m->move[i]){if(m->move[i]==id)return;i++;}
 if(i==4){memmove(m->move,m->move+1,3*sizeof(int));memmove(m->pp,m->pp+1,3*sizeof(int));i--;}
 m->move[i]=id;m->pp[i]=moves[id].pp;
}
#include "lessons.h"
static void learnLevel(Mon*m,int start){
 const struct Species*s=&dex[m->n];
 for(int i=s->start;i<s->start+s->count;i++)if(learn[i].lv>=start&&learn[i].lv<=m->level)learnMove(m,learn[i].m);
}
static Mon createMon(int n,int lv){
 Mon m={.n=n,.level=lv};m.hp=maxhp(m);learnLevel(&m,0);
 bool hit=false;for(int j=0;j<4;j++)if(moves[m.move[j]].power)hit=true;
 if(!hit)learnMove(&m,33);
 return m;
}
static bool goodTeam(const struct Team*t){
 if((unsigned)t->count>6||t->balls<0||t->potions<0)return false;
 for(int i=0;i<t->count;i++){
  Mon m=t->slot[i];
  if((unsigned)m.n>=1550||!dex[m.n].hp||m.level<1||m.level>100||m.hp<0||m.hp>maxhp(m))return false;
  for(int j=0;j<4;j++)if((unsigned)m.move[j]>=1000||m.pp[j]<0||m.pp[j]>moves[m.move[j]].pp)return false;
 }
 return true;
}
static void healTeam(void){
 memset(conditions,0,sizeof conditions);
 for(int i=0;i<party.count;i++){
  Mon*m=&party.slot[i];m->hp=maxhp(*m);
  for(int j=0;j<4;j++)m->pp[j]=moves[m->move[j]].pp;
 }
}

// Cumulative thresholds. The save holds progress within the current level.
static int threshold(int curve,int l){
 if(l<=1)return 0;
 int cube=l*l*l;
 switch(curve){
 case 1:
  if(l<=50)return cube*(100-l)/50;
  if(l<=68)return cube*(150-l)/100;
  if(l<=98)return cube*((1911-10*l)/3)/500;
  return cube*(160-l)/100;
 case 2:
  if(l<=15)return cube*((l+1)/3+24)/50;
  if(l<=36)return cube*(l+14)/50;
  return cube*(l/2+32)/50;
 case 3:return 6*cube/5-15*l*l+100*l-140;
 case 4:return 4*cube/5;
 case 5:return 5*cube/4;
 default:return cube;
 }
}
static int nextLevel(const Mon*m){
 int c=growth[m->n].curve;
 return threshold(c,m->level+1)-threshold(c,m->level);
}
static bool gainExp(Mon*m,int amount){
 if(m->level>=100)return false;
 int before=m->level;
 m->exp+=amount;
 while(m->level<100&&m->exp>=nextLevel(m)){
  int old=maxhp(*m);
  m->exp-=nextLevel(m);
  m->level++;
  m->hp+=maxhp(*m)-old;
  const struct Species*s=dex+m->n;
  for(int i=s->start;i<s->start+s->count;i++)if(learn[i].lv==m->level)offerMove(m,learn[i].m);
 }
 if(m->level==100)m->exp=0;
 struct Growth g=growth[m->n];
 if(before==m->level||!g.target||m->level<g.level)return false;
 int missing=maxhp(*m)-m->hp;
 m->n=g.target;
 m->hp=maxhp(*m)-missing;
 if(m->hp<1)m->hp=1;
 const struct Species*s=&dex[m->n];
 for(int i=s->start;i<s->start+s->count;i++)
  if(!learn[i].lv||learn[i].lv==m->level)offerMove(m,learn[i].m);
 return true;
}
