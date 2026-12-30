#include <stdbool.h>
#include <assert.h>
static bool atlasShadows=true;
#define FIELD_PATH "/dev/shm/forest.bin"
#include "field.h"
int main(){
 static uint16_t p[40960],dst[40960];
 for(int i=0;i<6;i++){
  atlasShadows=true;
  int ids[]={2,33,34,35,36};assert(loadField(i<3?0x928adec:0x9217b18));
  fieldOX=(i%3==0?0:144);fieldOY=i%3==2?116:30;
  fieldRender(dst,p);
  char path[80];sprintf(path,"/tmp/treecheck%d.rgb",i);FILE*f=fopen(path,"wb");fwrite(dst,2,40960,f);fclose(f);
 }
}
