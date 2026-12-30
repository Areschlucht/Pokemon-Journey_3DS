#include <assert.h>
#define DATA "romfs/"
#define FIELD_PATH DATA "field.bin"
#define SAVE_DIR "/dev/shm/medicinetest"
#include "world.h"
static void selectDrug(int id){
 int a[ITEMS],b[ITEMS],n=bagItems(a,b);
 for(int i=0;i<n;i++)if(loot[a[i]].id==id){
  bagPage=i/6;chooseItem(i%6);assert(selectedItem==id);bagDraw(*menu);return;
 }
 assert(0);
}
int main(void){
 party.count=3;
 for(int i=0;i<3;i++)party.slot[i]=createMon(1,15);
 party.slot[1].hp=0;conditions[2].kind=TOXIC_POISON;
 medicine[33]=medicine[48]=medicine[49]=medicine[52]=1;
 openBag();
 selectDrug(33);assert(bagRow==1);
 chooseItem(0);assert(medicine[33]==1);
 chooseItem(1);assert(!medicine[33]&&party.slot[1].hp==maxhp(party.slot[1])/2);
 selectDrug(48);assert(bagRow==2);chooseItem(2);assert(!conditions[2].kind);
 party.slot[1].pp[1]=0;
 selectDrug(49);assert(bagRow==1);chooseItem(1);assert(recipient==1&&bagRow==1);
 bagDraw(*menu);bagBack();assert(recipient==-1&&bagRow==1);
 chooseItem(1);chooseItem(0);assert(medicine[49]==1);
 chooseItem(1);assert(!medicine[49]&&party.slot[1].pp[1]==10);
 party.slot[2].pp[0]=party.slot[2].pp[1]=0;
 selectDrug(52);chooseItem(2);assert(!ppMissing(party.slot+2)&&!medicine[52]);
 puts("Revive, status cure, move targeting, cancellation and all-move PP restoration passed");
}
