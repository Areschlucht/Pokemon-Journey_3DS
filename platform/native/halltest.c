#define DATA "romfs/"
#define FIELD_PATH DATA "field.bin"
#define SAVE_DIR "/dev/shm/archive-save"
#include "world.h"
#include <assert.h>
int main(void){
 remove(slots[0]);remove(slots[1]);assert(initGame());chooseStarter(0);
 assert(moveMap(85,5,5,0,false));
 assert(savePosition()&&restore()&&!hallCount());
 int oak=personAt(5,4);assert(oak>=0);
 for(int j=0;j<12;j++){
  party.count=6;
  for(int i=0;i<6;i++)party.slot[i]=createMon(starters[i],40+j);
  victories[338/8]|=1<<(338%8);
  talk(oak);talk(oak);assert(hall.total==j+1);
  assert(returnChampion()&&moveMap(85,5,5,0,false));
 }
 assert(savePosition());memset(&hall,0,sizeof hall);assert(restore());
 assert(hallCount()==10&&hall.total==12);
 panel(ROSTER);hallOpen=true;
 for(int i=0;i<10;i++){
  assert(hall.teams[hallIndex].level[0]==51-i);
  renderGame();hallTurn(1);
 }
 assert(!hallIndex);hallTurn(-1);assert(hallIndex==9);
 FILE*f=fopen(slots[generation&1],"r+b");assert(f);
 assert(!fseek(f,sizeof(struct Save),SEEK_SET));fputc(0,f);fclose(f);
 unsigned g=generation;
 assert(restore()&&generation==g&&beaten(1001)&&party.count==6&&!hallCount());
 puts("Legacy save, duplicate visits, latest 10 of 12, paging, damage recovery passed");
}
