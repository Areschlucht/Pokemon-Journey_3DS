#define main testMaps
#include "check.c"
#undef main
int main(void){
 remove(slots[0]);remove(slots[1]);assert(initGame());chooseStarter(0);
 for(int saved=0;saved<2;saved++)for(int doubles=0;doubles<=1;doubles++){
  for(int i=310;i<=313;i++)victories[i/8]|=1<<(i%8);
  victories[125]|=2;
  checkpoint=saved?centerIndex(268):0;assert(loadRoute(84));
  party.count=2;party.slot[1]=party.slot[0];
  party.slot[0].hp=party.slot[1].hp=0;
  paired=doubles;format=doubles;rival=-1;phase=COMMAND;
  if(doubles)finishRound();else assert(checkFaint());
  assert(current==(saved?268:STARTCITY)&&phase==RESULT&&beaten(1001));
  for(int i=310;i<=313;i++)assert(!beaten(i));
  action(0);assert(loadRoute(80)&&!leagueDoor(81));page=-1;
 }
 puts("Single and double League defeats relock gates and preserve Hall registration");
}
