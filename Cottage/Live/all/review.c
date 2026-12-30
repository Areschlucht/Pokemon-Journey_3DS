#include <stdbool.h>
#include <assert.h>
static bool atlasShadows=true;
#define FIELD_PATH "/dev/shm/forest.bin"
#include "field.h"
int main(void){
 static uint16_t p[40960],dst[40960];
 int indices[]={52,0,0};for(int m=0;m<3;m++){int i=indices[m];{
  const struct StoreSite*s=storeSites+i;
  assert(loadField(s->id));
  int j=m==1?0:-1;{
   fieldOX=s->x+(s->mart?32:40)-120+j*57;fieldOY=s->y-108;
   fieldRender(dst,p);
   char name[80];sprintf(name,"/dev/shm/review%d_%d.rgb",i,j+1);FILE*f=fopen(name,"wb");fwrite(dst,2,40960,f);fclose(f);
  }
  printf("%d %s %d\n",i,shopLocation,s->mart);
 }
}
}
