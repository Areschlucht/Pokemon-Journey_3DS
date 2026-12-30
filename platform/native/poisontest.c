#define DATA "romfs/"
#define FIELD_PATH DATA "field.bin"
#define SAVE_DIR "/dev/shm/poisontest"
#include <assert.h>
#include "world.h"
int main(void){
 assert(home());
 party.count=5;
 int kinds[]={POISONED,TOXIC_POISON,POISONED,BURNED,TOXIC_POISON};
 int hp[]={3,2,1,7,0};
 for(int i=0;i<5;i++){
  party.slot[i]=createMon(133,10);
  party.slot[i].hp=hp[i];
  conditions[i]=(struct Condition){kinds[i],2};
 }
 for(int i=0;i<8;i++){
  step(-1);
  step(i%2);
  assert(remain&&party.slot[0].hp==3-i/4);
  while(remain)step(-1);
  assert(party.slot[0].hp==3-(i+1)/4);
  if(i==3){
   assert(notice&&strstr(status,"wore off"));
   assert(party.slot[1].hp==1&&!conditions[1].kind&&!conditions[1].turns);
   assert(party.slot[2].hp==1&&!conditions[2].kind);
  }
 }
 assert(!conditions[0].kind&&party.slot[3].hp==7&&party.slot[4].hp==0);
 puts("Field poison timing, recovery and party checks passed");
}
