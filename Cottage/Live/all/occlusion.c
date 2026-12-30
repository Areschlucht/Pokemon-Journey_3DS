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
 assert(alignField(p,ram)&&makeActors(p));captureTrainer(p);
 assert(trainerReady);
 int x=fieldOX,y=fieldOY;
 for(int i=0;i<6;i++){
  memset(actor,0,sizeof actor);
  for(int j=0;j<20;j++)memcpy(actor[68+j]+112,trainerMask[j],16);
  fieldOX=i%3==0?x:i%3==1?592-120:528-120;
  fieldOY=i%3==0?y:i%3==1?125-119:162-134;
  atlasShadows=i<3;
  fieldRender(dst,p);
  char path[80];sprintf(path,"/tmp/occ%d.rgb",i);f=fopen(path,"wb");fwrite(dst,2,40960,f);fclose(f);
 }
}
