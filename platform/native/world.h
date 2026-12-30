#include <stdbool.h>
static bool atlasShadows=true,journeyBlue;
#include "field.h"
#include "atlas-art.h"
#include "travel.h"
#include "team.h"
#include "inventory.h"
#include "progress.h"
static uint16_t sprites[6][22][16],scene[160][256],canvas[160][256],menu[240][512];
#include "read.h"
#include "combat.h"
#include "battleview.h"
#include "counter.h"
#include "ferry.h"
static bool initGame(void){
 FILE*f=fopen(DATA "actors.bin","rb");if(!f)return false;
 int n=fread(sprites,1,sizeof sprites,f);fclose(f);
 if(n!=sizeof sprites)return false;
 f=fopen(DATA "people.bin","rb");if(!f)return false;
 n=fread(portraits,1,sizeof portraits,f);fclose(f);if(n!=sizeof portraits)return false;
 if(restore())return true;
 if(!home())return false;
 fy=py+16;return true;
}
static void fieldPoison(void){
 static unsigned steps;
 bool poisoned=false,cured=false;
 for(int i=0;i<party.count;i++){
  struct Condition*c=conditions+i;
  Mon*m=party.slot+i;
  if(m->hp<=0||(c->kind!=POISONED&&c->kind!=TOXIC_POISON))continue;
  poisoned=true;
  if(steps!=3)continue;
  if(m->hp>1)m->hp--;
  if(m->hp==1){*c=(struct Condition){0};cured=true;}
 }
 steps=poisoned?(steps+1)%4:0;
 if(cured)notifyUser("Poison wore off at 1 HP!");
 else if(poisoned&&!steps)notifyUser("Poison hurt your team!");
}
static void step(int d){
 if(!remain){
  if(d<0)return;
  dir=d;
  int from=current,x0=px,y0=py;
  if(travel(d)){
   if(current!=from||px!=x0||py!=y0)fieldPoison();
   if(atCenter()&&party.count){checkpoint=centerIndex(current);healTeam();notifyUser("Team fully healed!");}
   return;
  }
  tx=px+vx[d]*16;ty=py+vy[d]*16;
  if(tx<0||ty<0||tx>=mapW||ty>=mapH)return;
  if(personAt(tx/16,ty/16)>=0||itemAt(tx/16,ty/16)>=0)return;
  int pos=ty/16*(mapW/16)+tx/16;
  bool jump=isLedge(pos,d);
  if(jump){
   tx+=vx[d]*16;ty+=vy[d]*16;
   if(tx<0||ty<0||tx>=mapW||ty>=mapH)return;
   if(personAt(tx/16,ty/16)>=0||itemAt(tx/16,ty/16)>=0)return;
   pos=ty/16*(mapW/16)+tx/16;
  }
  if(solid[pos]&3)return;
  leaping=jump;
  oldx=px;oldy=py;remain=jump?32:16;
  fd=fx<px?2:fx>px?3:fy<py?1:fy>py?0:d;
 }
 px+=vx[dir]*2;py+=vy[dir]*2;
 fx+=(oldx-fx)*2/remain;fy+=(oldy-fy)*2/remain;
 remain-=2;
 if(!remain){
  fieldPoison();
  leaping=false;
  if(slipperyIce(px/16,py/16)){
   int x=px/16+vx[dir],y=py/16+vy[dir];
   // Chain another tile without exposing a stationary frame to input,
   // saving or encounters. Every exit from the ice is a normal floor tile.
   if(validTile(current,x,y)&&!(solid[y*areas[current].w+x]&3)&&
      personAt(x,y)<0&&itemAt(x,y)<0){
    oldx=px;oldy=py;tx=x*16+8;ty=y*16+8;
    fd=dir;remain=16;return;
   }
  }
  if(!breakIce()&&!spotted())encounter();
 }
}
#include "follow.h"
static void drawPerson(int x,int y,int facing,int buddy){
 if(buddy){drawFollower(x,y,facing);return;}
 int index=2*(facing==3?2:facing)+buddy;
 for(int j=0;j<22;j++)for(int i=0;i<16;i++){
  int u=x+i-8,v=y+j-14;
  uint16_t c=sprites[index][j][facing==3?15-i:i];
  if(c&&(unsigned)u<240&&(unsigned)v<160){scene[v][u]=c;actor[v][u]=1;}
 }
}
static void renderGame(void){
 if(lessonCount||phase!=WALK){battleView();return;}
 fieldOX=px-120;fieldOY=py-80;
 memset(actor,0,sizeof actor);
 for(int j=0;j<160;j++)for(int i=0;i<240;i++){
  int x=fieldOX+i,y=fieldOY+j;
  scene[j][i]=(unsigned)x<mapW&&(unsigned)y<mapH?tones[3][mapArt[y*mapW+x]]:0;
 }
 if(current==116&&cracks)for(int y=0;y<20;y++)for(int x=0;x<20;x++)if(cracks&thinIce(x,y))for(int j=1;j<15;j++){
  int u=x*16+8+(j<7?j/2:5-j/2)-fieldOX,v=y*16+j-fieldOY;
  if((unsigned)u<240&&(unsigned)v<160)scene[v][u]=0x2231;
 }
 population(false);
 int bob=leaping?ledgeLift():(remain>=6&&remain<=12);
 bool follow=fx!=px||fy!=py;
 if(follow&&fy<=py)drawPerson(120+fx-px,80+fy-py-bob,fd,1);
 drawPerson(120,80-bob,dir,0);
 captureTrainer(*scene);
 if(follow&&fy>py)drawPerson(120+fx-px,80+fy-py-bob,fd,1);
 population(true);
 if(voxelView())fieldRender(*canvas,*scene);
 if(page>=0)dialogue();
 Color*b=*menu;backdrop(b);
 if(sailing){ferryView(b);return;}
 if(bag){bagDraw(b);return;}
 ribbon(b,8,6,164,29);caption(b,15,12,areas[current].name,1);ribbon(b,242,6,70,29);caption(b,260,12,"Save",1);
 atlasBox(b,8,39,304,150,cream);
 int span=mapW>2*mapH?mapW:2*mapH;
 for(int j=0;j<144;j++)for(int i=0;i<288;i++){
  int x=mapW/2+(i-144)*span/288,y=mapH/2+(j-72)*span/288;
  if((unsigned)x<mapW&&(unsigned)y<mapH)menu[j+42][i+16]=tones[2][mapArt[y*mapW+x]];
 }
 int u=160+(px-mapW/2)*288/span,v=114+(py-mapH/2)*288/span;
 rect(b,u-4,v-4,9,9,ink);rect(b,u-3,v-3,7,7,paper);rect(b,u-2,v-2,5,5,red);
 ribbon(b,8,194,148,40);caption(b,19,206,fieldEnabled&&!voxelView()?"X   2D only":fieldEnabled?"X   Voxel ON":"X   Voxel OFF",1);
 atlasBox(b,163,194,149,40,cream);
 label(b,173,206,!voxelView()?"Shaders   --":atlasShadows?"Y  Shaders ON":"Y  Shaders OFF",voxelView()?ink:0x8410);
 if(leaderOffer()){ribbon(b,78,91,164,40);caption(b,103,103,"X   Rematch",1);}
 if(page>=0||ventFacing()||mansionSwitch()||binFacing()>=0||nearSign()||facingPerson()>=0||facingItem()>=0){ribbon(b,106,151,108,32);caption(b,120,159,page>=0?(page+1<endPage?"A   Next":"A   Close"):facingItem()>=0?"A   Take":facingPerson()>=0?"A   Talk":"A   Read",1);}
 if(page<0){ribbon(b,176,6,62,29);caption(b,194,12,"Bag",1);}
 if(!bag&&page<0){ribbon(b,14,46,70,26);caption(b,22,51,"Party",1);}
 if(current==51&&page<0){for(int i=0;i<3;i++){ribbon(b,15+98*i,82,92,44);caption(b,48+98*i,96,i==0?"B1":i==1?"B2":"B4",1);}caption(b,22,141,"Walk down or tap a floor",1);}
 if(ferryAvailable()){ribbon(b,106,76,108,32);caption(b,116,84,"A  Ferry",1);}
 if(notice&&status&&page<0&&!bag){
  ribbon(b,14,106,291,32);caption(b,24,114,status,1);
 }
 if(page<0&&!bag&&(atCenter()||atShop())){ribbon(b,14,76,105,28);caption(b,22,82,atCenter()?"A  PC":"A  Shop",1);}
 if(desk!=CLOSED)deskView();
}
