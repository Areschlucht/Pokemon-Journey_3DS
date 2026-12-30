#define main testMaps
#include "check.c"
#undef main
int main(void){
 remove(slots[0]);remove(slots[1]);assert(initGame());
 int valid=0;
 for(unsigned i=0;i<sizeof people/sizeof *people;i++){
  const struct Sign*t=&people[i].text;
  for(int d=0;d<4;d++){
   if(!moveMap(t->area,t->x-vx[d],t->y-vy[d],d,false))continue;
   if(facingPerson()!=(int)i||facingItem()>=0)continue;
   interact();assert(page==t->start);renderGame();
   while(page>=0)interact();
   valid++;break;
  }
 }
 printf("%d NPC interactions\n",valid);
 for(int i=0;i<(int)ITEMS;i++){
  for(int d=0;d<4;d++){
   if(!moveMap(loot[i].area,loot[i].x-vx[d],loot[i].y-vy[d],d,false))continue;
   if(facingItem()!=i)continue;
   interact();assert(taken(i)&&facingItem()<0);break;
  }
 }
 int which[ITEMS],qty[ITEMS],c=bagItems(which,qty),total=0;
 for(int i=0;i<(int)ITEMS;i++)total+=taken(i);
 printf("%d pickups, %d distinct items\n",total,c);
 bag=true;for(bagPage=0;bagPage*6<c;bagPage++)renderGame();
 assert(savePosition());memset(collected,0,BYTES);assert(restore());assert(bagItems(which,qty)==c);
}
