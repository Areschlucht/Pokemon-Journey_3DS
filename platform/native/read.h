#include "hideout.h"
#include "signs.h"
static int page=-1,endPage;
#include "people.h"
static const struct Sign*nearSign(void){
 if(remain)return NULL;
 for(unsigned i=0;i<sizeof signs/sizeof *signs;i++){
  const struct Sign*s=signs+i;
  if(s->area==current&&s->x==px/16+vx[dir]&&s->y==py/16+vy[dir])return s;
 }
 return NULL;
}
static int pending=-1;
#include "gates.h"
static bool leagueDoor(int target){
 if(!party.count||target<80||target>85||target<=current&&current!=333)return true;
 if(target==80?badgeCount()==8:beaten(target==85?338:310+target-81))return true;
 talking=pending=-1;page=LOCK_PAGE+(target!=80);endPage=page+1;return false;
}
static void challenge(int i);
#include "encore.h"
static void talk(int i){
 talking=i;
 page=people[i].text.start;endPage=people[i].text.end;
 pending=-1;
 if(current==85&&beaten(338)&&people[i].text.area==85){victories[125]|=2;registerTeam();}
 const struct Duel*d=duels+i;
 if(!d->tid||!party.count)return;
 if(beaten(d->tid)){
  if(d->tid<=320&&leaderLines[d->tid].end){page=leaderLines[d->tid].second;endPage=leaderLines[d->tid].end;}
  else{page=d->after;endPage=d->end;}
 }
 else pending=i;
}
static void interact(void){
 if(page>=0){if(++page>=endPage){if(current==85&&talking>=0&&people[talking].text.area==85&&returnChampion())return;page=-1;if(pending>=0){challenge(pending);pending=-1;}else if(talking>=0){int t=duels[talking].tid;if(t<=320&&leaderLines[t].end&&endPage==duels[talking].end){page=leaderLines[t].first;endPage=leaderLines[t].second;}}}return;}
 if(ventFacing()){victories[125]|=32;notifyUser("Secret stairs unlocked!");return;}
 if(mansionSwitch()){victories[125]|=16;refreshGates();notifyUser("The shutters opened!");return;}
 int bin=binFacing();if(bin>=0){checkBin(bin);return;}
 int pick=facingItem();if(pick>=0){pickup(pick);return;}
 talking=facingPerson();if(talking>=0){talk(talking);return;}
 const struct Sign*s=nearSign();
 if(s){page=s->start;endPage=s->end;}
}
static void dialogue(void){
 static Color boxPixels[44*512];
 atlasBox(boxPixels,0,0,232,44,cream);
 label(boxPixels,9,5,pages[page][0],ink);
 label(boxPixels,9,21,pages[page][1],ink);
 for(int j=0;j<44;j++)memcpy((voxelView()?canvas:scene)[113+j]+4,boxPixels+512*j,464);
}
