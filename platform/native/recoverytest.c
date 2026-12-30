#define main testMaps
#include "check.c"
#undef main
int ropes(void){
 int w[ITEMS],q[ITEMS],n=bagItems(w,q);
 for(int i=0;i<n;i++)if(loot[w[i]].id==120){bagPage=i/6;bagRow=i%6;return q[i];}
 return 0;
}
int main(void){
 remove(slots[0]);remove(slots[1]);assert(initGame());chooseStarter(0);
 for(unsigned i=1;i<=21;i++){
  checkpoint=i;
  if(!returnToCenter()){printf("Blocked %d\n",centers[i-1]);continue;}
  assert(current==centers[i-1]);
 }
 assert(moveMap(190,19,30,0,false));step(0);assert(current==268&&checkpoint==2);
 int n=0;for(int i=0;i<ITEMS;i++)if(loot[i].id==120){pickup(i);n++;}
 openBag();assert(ropes()==n);chooseItem(bagRow);assert(bag&&ropes()==n);bag=false;
 assert(moveMap(210,18,6,0,false)&&travel(0)&&current==6&&entrance);
 format=2;assert(savePosition());checkpoint=entrance=format=0;
 assert(restore()&&checkpoint==2&&entrance&&format==2);
 openBag();assert(ropes()==n);chooseItem(bagRow);
 assert(!bag&&current==210&&px/16==18&&py/16==6&&ropes()==n-1);
 assert(savePosition());ropesUsed=0;assert(restore()&&ropes()==n-1);
 paired=false;party.slot[0].hp=0;checkFaint();assert(current==268&&party.slot[0].hp);
 puts("Checkpoint, blackout, Escape Rope, quantity and reload passed");
}
