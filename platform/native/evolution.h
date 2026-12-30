#include "stones.h"
// Unused low medicine counters store purchased quantities and spent pickups.
// They already participate in save validation and old saves start at zero.
static const int stoneIds[]={211,212,213,214,216,217};
static const char*stoneNames[]={"Fire Stone","Water Stone","Thunder Stone","Leaf Stone","Sun Stone","Moon Stone"};
static int resource(int id){
 if(id==102)return 7;
 for(int i=0;i<6;i++)if(stoneIds[i]==id)return i+1;
 return 0;
}
static int targetSpecies(int n,int id){
 for(unsigned k=0;k<sizeof stones/sizeof *stones;k++)
  if(stones[k].from==n&&stones[k].item==id)return stones[k].to;
 return 0;
}
static int ownedResource(int id){
 int k=resource(id);if(!k)return 0;
 int n=medicine[k]-medicine[k+8];
 for(int i=0;i<(int)ITEMS;i++)if(loot[i].id==id&&taken(i))n+=loot[i].qty;
 return n>0?n:0;
}
static bool eligible(int id,const Mon*m){
 return id==102?m->level<100:targetSpecies(m->n,id)!=0;
}
static bool evolveItem(int id,int slot){
 if((unsigned)slot>=party.count||!ownedResource(id))return false;
 Mon*m=party.slot+slot;
 if(!eligible(id,m))return false;
 int k=resource(id),hp=m->hp;
 if(id==102){
  int carry=m->exp;
  gainExp(m,nextLevel(m)-carry);
  m->exp=0;
 }else{
  int missing=maxhp(*m)-hp;
  m->n=targetSpecies(m->n,id);
  m->hp=maxhp(*m)-missing;
  if(m->hp<1)m->hp=1;
  const struct Species*s=dex+m->n;
  for(int j=s->start;j<s->start+s->count;j++)
   if(!learn[j].lv||learn[j].lv==m->level)offerMove(m,learn[j].m);
 }
 if(!hp)m->hp=0;
 if(medicine[k])medicine[k]--;else medicine[k+8]++;
 return true;
}
