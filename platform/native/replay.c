#define DATA "romfs/"
#define FIELD_PATH DATA "field.bin"
#define SAVE_DIR "/dev/shm/journey-replay"
#include "world.h"
#include <assert.h>
int main(int argc,char **argv){
 remove(slots[0]);remove(slots[1]);assert(initGame());srand(17);
 assert(moveMap(256,6,4,0,false));panel(CHOOSE);
 FILE*f=fopen(argc>1?argv[1]:"walk.inputs","rb");assert(f);
 int c,n=0,b=0,defeats=0,rematches=0;
 while((c=fgetc(f))!=EOF){
  n++;
  if(c>=64){assert(lessonCount&&c<=68);resolveLesson(c-64);continue;}
  assert(!lessonCount);
  if(c<4){assert(phase==WALK&&page<0&&!remain);step(c);while(remain)step(-1);}
  else if(c==6){assert(phase==WALK&&atShop()&&!remain&&page<0);int old=medicine[32];openDesk(BUY);transact(5);deskBack();assert(medicine[32]==old+1);}
  else if(c==7){assert(phase==WALK&&!remain&&page<0);openBag();int w[ITEMS],q[ITEMS],count=bagItems(w,q),j=0;while(j<count&&loot[w[j]].id!=32)j++;assert(j<count);bagPage=j/6;chooseItem(j%6);chooseItem(0);bagBack();assert(!bag);}
  else if(c==4){assert(phase==WALK&&!remain);interact();}
  else if(c==5){assert(phase==WALK&&acceptRematch());rematches++;}
  else{
   assert(c>=8&&phase!=WALK&&c-8<choices());
   if(phase==RESULT&&strstr(message[0],"team fainted"))defeats++;
   action(c-8);
  }
  if(b!=badgeCount()){b=badgeCount();printf("Badge %d at input %d, level %d\n",b,n,party.slot[0].level);}
 }
 fclose(f);
 printf("%d inputs, %d losses, %d rematches, %d wins\n",n,defeats,rematches,party.wins);
 assert(b==8&&phase==WALK&&current==188&&beaten(1001)&&hallCount()==1);
 struct Champions last=hall.teams[0];assert(last.count==1);printf("Champion team %s Lv%d\n",dex[last.n[0]].name,last.level[0]);
 assert(savePosition());memset(&party,0,sizeof party);memset(&hall,0,sizeof hall);
 assert(restore()&&hallCount()==1&&badgeCount()==8&&current==188);
 assert(!memcmp(&last,&hall.teams[0],sizeof last)&&party.slot[0].n==last.n[0]);
 puts("Hall registered, Pallet return and save reload passed");
}
