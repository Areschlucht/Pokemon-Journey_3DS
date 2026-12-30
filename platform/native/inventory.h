#include "loot.h"
#define ITEMS (sizeof loot/sizeof *loot)
#define BYTES ((ITEMS+7)/8)
static uint8_t collected[BYTES];
static bool bag;
static int medicine[53];
static int bagPage;
static bool taken(int i){return collected[i/8]&(1u<<(i%8));}
static int itemAt(int x,int y){
 for(int i=0;i<(int)ITEMS;i++)
  if(loot[i].area==current&&loot[i].x==x&&loot[i].y==y&&!taken(i))return i;
 return -1;
}
static void pickup(int i){
 static char msg[48];
 if(i<0||i>=(int)ITEMS||taken(i))return;
 collected[i/8]|=1u<<(i%8);
 if(loot[i].id==1)party.balls+=loot[i].qty;
 if(loot[i].id>28&&loot[i].id<=52)medicine[loot[i].id]+=loot[i].qty;
 if(loot[i].id==28)party.potions+=loot[i].qty;
 snprintf(msg,sizeof msg,"Found %s x%d",loot[i].name,loot[i].qty);
 notifyUser(msg);
}
#include "evolution.h"
static int bagItems(int*which,int*qty){
 int count=0;
 unsigned spent=ropesUsed;
 for(unsigned i=0;i<ITEMS;i++){int q=loot[i].id==1?party.balls:loot[i].id==28?party.potions:loot[i].id>28&&loot[i].id<=52?medicine[loot[i].id]:0;
  if(resource(loot[i].id))q=ownedResource(loot[i].id);if(!q)continue;int j=0;while(j<count&&loot[which[j]].id!=loot[i].id)j++;
  if(j==count){which[count]=i;qty[count++]=q;}
 }
 for(unsigned i=0;i<ITEMS;i++)if(taken(i)&&!resource(loot[i].id)&&loot[i].id!=1&&(loot[i].id<28||loot[i].id>52)){
  if(loot[i].id==120&&spent){spent--;continue;}
  int j=0;while(j<count&&loot[which[j]].id!=loot[i].id)j++;
  if(j==count){which[j]=i;qty[j]=0;count++;}
  qty[j]+=loot[i].qty;
 }
 return count;
}
#include "medicine.h"
static void bagDraw(uint16_t*b){
 int which[ITEMS],qty[ITEMS],count=bagItems(which,qty);
 char msg[36];int n=count?(count+5)/6:1;
 if(bagPage>=n)bagPage=n-1;
 if(bagPage<0)bagPage=0;
 atlasBox(b,8,6,304,182,cream);ribbon(b,10,8,300,28);
 snprintf(msg,sizeof msg,"Bag                 %d / %d",bagPage+1,n);
 int rows=bagCount(count);
 if(bagRow>=rows)bagRow=0;
 if(selectedItem)snprintf(msg,sizeof msg,"%.16s  %s",itemLabel,recipient>=0?"Choose move":"Choose target");
 label(b,20,14,bagHint?bagHint:msg,paper);
 if(!rows)caption(b,60,98,"Your bag is empty.",0);
 for(int j=0;j<rows;j++){
  int y=44+j*23;
  if(j==bagRow)rect(b,18,y-3,282,21,mint);
  if(recipient>=0){
   Mon*m=party.slot+recipient;int k=m->move[j];
   snprintf(msg,sizeof msg,"%.15s  %d/%d PP",moves[k].name,m->pp[j],moves[k].pp);
  }else if(selectedItem){
   Mon m=party.slot[j];
   if(resource(selectedItem))snprintf(msg,sizeof msg,"%.11s  %.12s",dex[m.n].name,selectedItem==102?(m.level<100?"Level up":"Max level"):targetSpecies(m.n,selectedItem)?dex[targetSpecies(m.n,selectedItem)].name:"No effect");else if(!m.hp)snprintf(msg,sizeof msg,"%.12s  Fainted",dex[m.n].name);
   else if(selectedItem>=49)snprintf(msg,sizeof msg,"%.12s  %d PP missing",dex[m.n].name,ppMissing(&m));
   else snprintf(msg,sizeof msg,"%.12s  %d/%d %s",dex[m.n].name,m.hp,maxhp(m),ailmentLabel(conditions[j].kind));
  }else{
   int i=bagPage*6+j;
   snprintf(msg,sizeof msg,"%.19s  x%d",loot[which[i]].name,qty[i]);
  }
  label(b,22,y,msg,acceptsRow(j)?ink:0x8410);
  rect(b,20,y+19,279,1,mint);
 }
 if(!selectedItem){ribbon(b,8,194,88,40);caption(b,40,206,"<",1);
 ribbon(b,224,194,88,40);caption(b,264,206,">",1);}
 ribbon(b,100,194,120,40);caption(b,132,206,"B  Back",1);
}
