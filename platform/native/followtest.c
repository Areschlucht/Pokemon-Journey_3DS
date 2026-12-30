#include <assert.h>
#define main testMaps
#include "check.c"
#undef main
int main(void){
 int total=0,right=0;
 party.count=1;
 for(int n=1;n<1550;n++)if(dex[n].hp){
  party.slot[0]=createMon(n,5);
  for(int d=0;d<4;d++)for(remain=0;remain<=8;remain+=8){
   memset(actor,0,sizeof actor);
   drawPerson(120,80,d,1);
   assert(follower.species==n);
   int pixels=0;
   for(int y=56;y<88;y++)for(int x=104;x<136;x++)pixels+=actor[y][x];
   assert(pixels>0);
   drawPerson(0,0,d,1);drawPerson(239,159,d,1);
  }
  total++;right+=follower.hasRight;
 }
 assert(total>0);
 printf("%d followers, %d distinct right-facing sets\n",total,right);
}
