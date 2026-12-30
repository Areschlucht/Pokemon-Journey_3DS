#include <stdbool.h>
#include <assert.h>
static bool atlasShadows=true;
#define FIELD_PATH "/dev/shm/forest.bin"
#define DISTRICT_PATH "/dev/shm/district.bin"
#include "field.h"
int main(void){
 static uint16_t p[40960],dst[40960];
 for(unsigned i=0;i<sizeof districts/sizeof *districts;i++){
  const struct District*s=districts+i;
  assert(loadField(s->id));
  for(int j=0;j<4;j++){
   fieldOX=s->x+s->w/2-120+(j==1?-50:j==2?50:0);
   fieldOY=s->y+s->end-110-(j==3?s->h-60:s->h>100?25:0);
   atlasShadows=j!=2;worldMinute=j?940:720;
   fieldRender(dst,p);
   char path[80];sprintf(path,"/dev/shm/site%d_%d.rgb",i,j);FILE*f=fopen(path,"wb");fwrite(dst,2,40960,f);fclose(f);
  }
 }
}
