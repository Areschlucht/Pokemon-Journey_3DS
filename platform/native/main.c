#include <3ds.h>
#define DATA "romfs:/"
#include "world.h"
#include "audio.h"
#include "quit.h"
int main(void){
 mkdir("sdmc:/3ds",0777);
 if(R_FAILED(romfsInit())||!initGame())return 1;
 srand((unsigned)osGetTime());if(!party.count){moveMap(256,6,4,0,false);panel(CHOOSE);}
 gfxInit(GSP_RGB565_OES,GSP_RGB565_OES,false);
 gfxSetDoubleBuffering(GFX_TOP,false);gfxSetDoubleBuffering(GFX_BOTTOM,false);
 startAudio();
 bool dirty=true;
 while(aptMainLoop()){
  hidScanInput();u32 k=hidKeysHeld(),down=hidKeysDown();
  if(quitting){
   int action=down&(KEY_START|KEY_B)?2:down&KEY_A?1:down&KEY_X?3:0;
   if(down&KEY_TOUCH){touchPosition t;hidTouchRead(&t);action=quitTap(t.px,t.py);}
   if(quitAction(action))break;
   dirty=dirty||down;
  }else if((down&KEY_START)&&phase==WALK&&!remain&&!bag&&page<0&&desk==CLOSED&&!lessonCount&&!sailing){
   quitting=true;saveError=false;dirty=true;
  }else{
  struct AudioFrame before=audioFrame();
  if(notice&&!--notice)dirty=true;
 if(lessonCount){if(down){lessonInput(down);dirty=true;}}else if(sailing){if(down){ferryInput(down);dirty=true;}}else if(phase==WALK&&!bag&&ferryAvailable()&&(ferryTap(down)||((down&KEY_A)&&facingPerson()<0&&facingItem()<0&&!nearSign()))){sailing=true;destination=(portIndex()+1)%10;dirty=true;}else if(desk!=CLOSED){if(down){deskInput(down);dirty=true;}}else if(phase!=WALK){if(down){battleInput(down);dirty=true;}}else{
  bool reading=page>=0;
 if(!reading&&!bag&&!remain&&(down&KEY_L)&&!(k&KEY_R)){panel(ROSTER);dirty=true;}else
  if(bag){
   bagInput(down);
   if(down)dirty=true;
  }else if(!reading&&!remain&&(down&KEY_R)&&!(k&KEY_L)){openBag();dirty=true;}else{
  if(down&KEY_TOUCH){
   touchPosition t;hidTouchRead(&t);
   if(leaderOffer()&&t.px>=78&&t.px<242&&t.py>=91&&t.py<131)down|=KEY_X;
   if(current==51&&!reading&&!remain&&t.py>=82&&t.py<126&&t.px>=15&&t.px<309&&(t.px-15)%98<92){liftExit((t.px-15)/98);dirty=true;}
   if(t.py>=151&&t.py<183&&t.px>=106&&t.px<214)down|=KEY_A;
  }
  if(!reading&&!remain&&(atCenter()||atShop())){
   bool service=(down&KEY_A)&&facingPerson()<0&&facingItem()<0&&!nearSign();
   if(down&KEY_TOUCH){touchPosition t;hidTouchRead(&t);service=t.px>=14&&t.px<119&&t.py>=76&&t.py<104;}
   if(service){openDesk(atCenter()?DEPOSIT:BUY);dirty=true;}
  }
  if(reading&&(down&KEY_X)&&acceptRematch()){dirty=true;}else if(reading&&pending<0&&(down&KEY_B)){page=-1;dirty=true;}
  else if(desk==CLOSED&&(down&KEY_A)){interact();dirty=true;}
  if(desk==CLOSED&&!reading&&page<0){
  if(down&KEY_SELECT){savePosition();dirty=true;}
  if((k&(KEY_L|KEY_R))==(KEY_L|KEY_R)&&(down&KEY_B)){home();dirty=true;}
  if(down&KEY_TOUCH){
   touchPosition t;hidTouchRead(&t);
   if(t.py>=46&&t.py<72&&t.px>=14&&t.px<84&&!remain){panel(ROSTER);dirty=true;}
   if(t.py>=6&&t.py<35&&t.px>=176&&t.px<238&&!remain){openBag();dirty=true;}
   if(t.py>=6&&t.py<35&&t.px>=242){savePosition();dirty=true;}
   if(t.py>=194&&t.py<234&&t.px>=8&&t.px<312)down|=t.px<156?KEY_X:t.px>=163?KEY_Y:0;
  }
  if(down&KEY_X){fieldEnabled=!fieldEnabled;dirty=true;}
  if((down&KEY_Y)&&voxelView()){atlasShadows=!atlasShadows;dirty=true;}
  int d=k&(KEY_DUP|KEY_CPAD_UP)?0:k&(KEY_DDOWN|KEY_CPAD_DOWN)?1:k&(KEY_DRIGHT|KEY_CPAD_RIGHT)?2:k&(KEY_DLEFT|KEY_CPAD_LEFT)?3:-1;
  if(phase==WALK&&(d>=0||remain)){step(d);dirty=true;}
  }
  }
  }
  audioEvents(before,down);
  }
  if(dirty){
   renderGame();if(quitting)quitView();
   u16 *topFB=(u16*)gfxGetFramebuffer(GFX_TOP,GFX_LEFT,NULL,NULL);
   u16 *botFB=(u16*)gfxGetFramebuffer(GFX_BOTTOM,GFX_LEFT,NULL,NULL);
   for(int x=0;x<400;x++)for(int y=0;y<240;y++)topFB[x*240+239-y]=x<20||x>=380?0:(!lessonCount&&phase==WALK&&voxelView()?canvas:scene)[y*2/3][(x-20)*2/3];
   for(int x=0;x<320;x++)for(int y=0;y<240;y++)botFB[x*240+239-y]=menu[y][x];
   gfxFlushBuffers();gfxSwapBuffers();dirty=false;
  }
  gspWaitForVBlank();
 }
 stopAudio();
 gfxExit();romfsExit();return 0;
}
