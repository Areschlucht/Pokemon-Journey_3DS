#include <assert.h>
#define DATA "romfs/"
#define FIELD_PATH DATA "field.bin"
#define SAVE_DIR "/dev/shm/journeyTerrainTest"
#include "world.h"
int main(void){
 int count[4]={0},blocked=0,route=0;
 assert(initGame());
 for(int k=0;k<AREAS;k++)for(int j=ledgeStart[k];j<ledgeStart[k+1];j++){
  int tile=ledgeTiles[j]/4,d=ledgeTiles[j]%4;
  int x=tile%areas[k].w,y=tile/areas[k].w;
  assert(moveMap(k,x-vx[d],y-vy[d],d,false));
  assert(isLedge(tile,d)&&!isLedge(tile,d^1));
  assert(solid[tile]&3);
  int sx=px,sy=py;
  int ex=x+vx[d],ey=y+vy[d];
  bool obstacle=personAt(ex,ey)>=0||itemAt(ex,ey)>=0||personAt(x,y)>=0||itemAt(x,y)>=0;
  step(d);
  if(obstacle){assert(!remain&&px==sx&&py==sy);blocked++;continue;}
  assert(leaping&&remain==30);
  for(int n=1;n<8;n++)step(d^1);
  assert(ledgeLift()==8&&remain==16);
  if(k==207&&!route){assert(!savePosition());renderGame();}
  while(remain)step(-1);
  assert(!leaping&&px==ex*16+8&&py==ey*16+8&&fx==sx&&fy==sy);
  step(d^1);assert(!remain&&px==ex*16+8&&py==ey*16+8);
  count[d]++;if(k==207)route++;
 }
 printf("South %d East %d West %d Blocked %d Route 1 %d\n",count[1],count[2],count[3],blocked,route);
 assert(count[1]&&count[2]&&count[3]&&route);
}
