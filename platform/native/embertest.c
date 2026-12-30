// Exercise the supplied Mt. Ember summit warp from the upper terrace.
// This test does not imply that the terrace is accessible from the lowlands.
#include <assert.h>
#define DATA "romfs/"
#define FIELD_PATH DATA "field.bin"
#define SAVE_DIR "/dev/shm/ember-test"
#include "world.h"
static void walk(int d){step(d);while(remain)step(-1);}
int main(void){
 assert(moveMap(102,29,8,0,false));
 walk(0);assert(current==106&&px/16==9&&py/16==15);
 walk(0);assert(current==106&&px/16==9&&py/16==14);
 walk(1);assert(current==102&&px/16==29&&py/16==7);
 walk(1);assert(current==102&&py/16==8);
 for(int x=26;x<=32;x++){
  assert(moveMap(102,x,27,0,false));
  walk(0);assert(current==102&&px/16==x&&py/16==27);
 }
 puts("Mt. Ember summit warp, return and uphill collision passed");
}
