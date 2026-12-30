#include <stdbool.h>
#include <assert.h>
static bool atlasShadows=true;
#define FIELD_PATH "/dev/shm/forest.bin"
#include "field.h"
int main(){
 static uint16_t p[40960],dst[40960];
 static unsigned char ram[32768];
 FILE*f=fopen("/tmp/livehome/ram17","rb");assert(f&&fread(ram,1,32768,f)==32768);fclose(f);
 f=fopen("/tmp/livehome/raw17.rgb","rb");assert(f&&fread(p,2,40960,f)==40960);fclose(f);
 for(int i=0;i<3;i++){
  assert(alignField(p,ram)&&makeActors(p));worldMinute=390+i*345;
  fieldRender(dst,p);
  char path[80];sprintf(path,"/tmp/actors%d.rgb",i);f=fopen(path,"wb");fwrite(dst,2,40960,f);fclose(f);
 }
}
