#include <stdbool.h>
#include <assert.h>
static bool atlasShadows=true;
#define FIELD_PATH "/dev/shm/forest.bin"
#include "field.h"
int main(){
 static uint16_t p[40960],dst[40960],orig[40960];
 uint8_t ram[1024]={0};ram[0x2b5]=1;ram[0x2b6]=1;
 assert(loadField(0x928a7cc));
 fieldOX=storeSites[0].x+32-120;fieldOY=storeSites[0].y-108;
 int minutes[]={390,720,1080,1320};
 for(int i=0;i<4;i++){
 ram[0x2b8]=minutes[i]/60;ram[0x2b9]=minutes[i]%60;journeyClock(ram);
 assert(worldMinute==minutes[i]);atlasShadows=true;fieldRender(dst,p);
 char path[80];sprintf(path,"/tmp/day%d.rgb",i);FILE*f=fopen(path,"wb");fwrite(dst,2,40960,f);fclose(f);
 atlasShadows=false;fieldRender(dst,p);if(i)assert(!memcmp(orig,dst,sizeof dst));else memcpy(orig,dst,sizeof dst);
 }
 for(int m=0;m<1440;m++){worldMinute=m;sunlight();assert(sunDepth>0);}
}
