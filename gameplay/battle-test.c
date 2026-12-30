#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
enum {KEY_LEFT=1,KEY_RIGHT,KEY_UP,KEY_DOWN,KEY_A,KEY_B,KEY_L,KEY_R,KEY_START};
#include "journey-battle.h"
int main(int argc,char**argv){
 uint16_t p[256*160];
 for(int i=1;i<argc;i++){
  FILE *f=fopen(argv[i],"rb");assert(f&&fread(p,1,sizeof p,f)==sizeof p);fclose(f);
  journeyMenu=journeyDetect(p);
  printf("%s %d %d\n",argv[i],journeyMenu.kind,journeyMenu.cursor);
  assert(journeyMenu.kind==(i<5?1:2));assert(journeyMenu.cursor==(i-1)%4);
  assert(journeyHit(160,115)==-1);
  if(journeyMenu.kind==2){
    for(int y=191;y<240;y++)for(int x=0;x<320;x++){
      journeyHeld=false;
      assert(journeyInput(true,x,y,false)==((x>=82&&x<238&&y>=196&&y<234)?KEY_B:0));
      assert(journeyInput(true,x,y,false)==0);
    }
  }
  for(int j=0;j<4;j++){
    struct JourneyRect r=journeyTile(journeyMenu.kind,j);
    assert(journeyHit(r.x+r.w/2,r.y+r.h/2)==j);
    journeyHeld=false;
    int action=journeyInput(true,r.x+10,r.y+10,false);
    assert((action==KEY_A)==(j==journeyMenu.cursor));
    for(int k=0;k<15;k++)assert(journeyInput(true,r.x,r.y,false)!=KEY_A);
  }
 }
}
