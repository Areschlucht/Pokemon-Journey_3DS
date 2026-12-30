#include <stdbool.h>
#include <assert.h>
static bool atlasShadows=true;
#define FIELD_PATH "/dev/shm/forest.bin"
#include "field.h"
int main(){
 static uint16_t p[40960],dst[40960];
 for(int i=0;i<2;i++){
  atlasShadows=i;
  assert(loadField(0x928a7cc));
  fieldOX=storeSites[0].x+32-120;fieldOY=storeSites[0].y-108;
  fieldRender(dst,p);
  FILE*f=fopen(i?"/tmp/on.rgb":"/tmp/off.rgb","wb");fwrite(dst,2,40960,f);fclose(f);
 }
}
