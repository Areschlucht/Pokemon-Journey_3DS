#define DATA "romfs/"
#define FIELD_PATH DATA "field.bin"
#define SAVE_DIR "/dev/shm/journey-quit-test"
#include "world.h"
#include "quit.h"
#include <assert.h>
int main(void){
 assert(initGame());assert(moveMap(256,6,4,0,false));
 quitting=true;quitView();
 assert(!quitTap(21,54)&&!quitTap(22,100)&&!quitTap(298,190));
 assert(quitTap(22,54)==1&&quitTap(90,110)==2&&quitTap(297,211)==3);
 assert(!quitAction(2)&&!quitting);
 assert(quitAction(3));
 remain=1;quitting=true;assert(!quitAction(1)&&saveError&&quitting);
 quitView();
}
