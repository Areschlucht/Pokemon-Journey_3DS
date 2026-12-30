#include <stdbool.h>
#include <assert.h>
static bool atlasShadows=true;
#define FIELD_PATH "/dev/shm/forest.bin"
#include "field.h"
int main(void){
 static uint16_t p[40960],dst[40960];
 for(unsigned m=0;m<sizeof(storeMaps)/sizeof(*storeMaps);m++){assert(loadField(storeMaps[m].id));for(int y=0;y<mapH;y+=128)for(int x=0;x<mapW;x+=196){fieldOX=x-120;fieldOY=y-80;fieldRender(dst,p);}}
 for(int i=0;i<54;i++){
  const struct StoreSite*s=storeSites+i;
  assert(loadField(s->id));
  for(int j=-1;j<2;j++){
   fieldOX=s->x+(s->mart?32:40)-120+j*57;fieldOY=s->y-108;
   fieldRender(dst,p);
   char name[80];sprintf(name,"/dev/shm/fixed%d_%d.rgb",i,j+1);FILE*f=fopen(name,"wb");fwrite(dst,2,40960,f);fclose(f);
  }
  printf("%d %s %d\n",i,shopLocation,s->mart);
 }
}
