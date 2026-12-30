#define main testMaps
#include "check.c"
#undef main
int main(void){
 remove(slots[0]);remove(slots[1]);assert(initGame());chooseStarter(0);
 party.count=2;party.slot[1]=createMon(4,8);
 Mon*m=party.slot;*m=createMon(1,5);
 for(int j=0;j<4;j++){m->move[j]=(int[]){33,45,52,55}[j];m->pp[j]=1;}
 Mon before=*m;
 gainExp(m,threshold(growth[1].curve,20)-threshold(growth[1].curve,5));
 assert(lessonCount>=2&&!memcmp(m->move,before.move,sizeof m->move));
 int n=lessonCount,id=lessons[0].id;
 panel(RESULT);renderGame();lessonTap(160,55);assert(lessonCount==n);
 swapParty(0,1);assert(lessons[0].slot==1);
 lessonTap(164,112);assert(party.slot[1].move[3]==id&&party.slot[1].pp[3]==moves[id].pp);
 before=party.slot[1];while(lessonCount)lessonTap(80,210);
 assert(!memcmp(&before,party.slot+1,sizeof before));
 assert(goodTeam(&party));assert(savePosition()&&restore()&&party.slot[1].move[3]==id);
 printf("%d queued choices, swap, PP, decline, save passed\n",n);
}
