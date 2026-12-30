#define DATA "romfs/"
#define FIELD_PATH DATA "field.bin"
#define SAVE_DIR "/dev/shm/walktest"
#include "world.h"
#include <assert.h>
static unsigned char seen[AREAS][7500];
static struct Pos{short k,x,y;} queue[AREAS*7500];
static int count,nodes[AREAS];
void push(void){
 int x=px/16,y=py/16;
 assert(validTile(current,x,y));
 int pos=y*areas[current].w+x;
 if(seen[current][pos])return;
 seen[current][pos]=1;
 nodes[current]++;
 queue[count++]=(struct Pos){current,x,y};
}
int main(int argc,char **argv){
 bool campaign=argc>1;
 if(campaign){assert(moveMap(256,6,4,0,false));chooseStarter(0);page=-1;phase=ROSTER;} // Suppress random battles only.
 else assert(home());
 push();
 for(int i=0;i<count;i++){
  struct Pos p=queue[i];
  for(int d=0;d<4;d++){
   assert(moveMap(p.k,p.x,p.y,d,false));
   if(campaign){
    page=-1;
    int j=personAt(p.x+vx[d],p.y+vy[d]);
    int id=j<0?0:duels[j].tid;
    if(current==85&&j>=0&&!beaten(1001)){
     talk(j);assert(beaten(1001)&&nodes[9]);page=-1;
     for(int f=1;f<10;f++){assert(moveMap(9,32,7,0,false)&&sailTo(f));push();assert(sailTo(0));}
     assert(moveMap(p.k,p.x,p.y,d,false));
    }
    if(id&&!beaten(id)&&(current==325||id==250||(id>=310&&id<=320)||id==338)){
     printf("Simulated win %d from %d at %d,%d\n",id,current,p.x,p.y);
     victories[id/8]|=1<<(id%8);refreshGates();
     if(current==325||current==333||(current>=80&&current<=84)||badgeCount()==8){
      for(int q=0;q<i;q++)if(queue[q].k==current||(badgeCount()==8&&queue[q].k==333)){
       assert(count<AREAS*7500);queue[count++]=queue[q];
      }
     }
    }
    if(ventFacing()&&!beaten(1005)){interact();assert(beaten(1005));for(int q=0;q<i;q++)if(queue[q].k==309)queue[count++]=queue[q];}
    if(mansionSwitch()){interact();assert(beaten(1004));for(int q=0;q<i;q++)if(queue[q].k>=64&&queue[q].k<=67)queue[count++]=queue[q];}
    if(current==293&&binFacing()>=0&&!beaten(1000)){
     victories[125]|=1;refreshGates();
     for(int q=0;q<i;q++)if(queue[q].k==293)queue[count++]=queue[q];
    }
   }
   step(d);while(remain)step(-1);push();
   if(current==116&&thinIce(px/16,py/16)&&!nodes[117]){step(d^1);while(remain)step(-1);step(d);while(remain)step(-1);push();}
  }
 }
 for(int y=0;y<160;y++)for(int x=0;x<24;x++)if(seen[434][y*24+x]){printf("Northmost Route 23 row %d\n",y);y=160;break;}
 int talks=0,collect=0;
 for(unsigned i=0;i<sizeof people/sizeof *people;i++){
  const struct Sign*t=&people[i].text;
  for(int d=0;d<4;d++){
   int u=t->x-vx[d],v=t->y-vy[d];
   if(validTile(t->area,u,v)&&seen[t->area][v*areas[t->area].w+u]){if(i>=644&&duels[i].tid)printf("Reached %s area %d\n",rivals[duels[i].tid].name,t->area);talks++;break;}
  }
 }
 for(unsigned i=0;i<ITEMS;i++){
  const struct Pickup*t=loot+i;
  for(int d=0;d<4;d++){
   int u=t->x-vx[d],v=t->y-vy[d];
   if(validTile(t->area,u,v)&&seen[t->area][v*areas[t->area].w+u]){collect++;break;}
  }
 }
 printf("%d people and %d pickups have reachable adjacent tiles\n",talks,collect);
 if(campaign)assert(beaten(1001)&&nodes[85]&&beaten(338)&&badgeCount()==8);
 int total=0,tiles=0;
 for(int k=0;k<AREAS;k++)if(nodes[k]){
  total++;tiles+=nodes[k];
  printf("%d %s %d\n",k,areas[k].name,nodes[k]);
 }
 printf("%d reachable maps, %d tiles\n",total,tiles);
}
