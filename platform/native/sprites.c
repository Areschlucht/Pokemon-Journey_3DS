#include <stdbool.h>
#include <assert.h>
static bool atlasShadows=true;
#define FIELD_PATH "romfs/field.bin"
#include "field.h"
int main(){
 uint16_t p[40960];unsigned char ram[32768];
 FILE*out=fopen("romfs/actors.bin","wb");
 int ids[]={17,23,16};
 for(int n=0;n<3;n++){
 char s[120];sprintf(s,"/tmp/livehome/raw%d.rgb",ids[n]);FILE*f=fopen(s,"rb");fread(p,2,40960,f);fclose(f);
 sprintf(s,"/tmp/livehome/ram%d",ids[n]);f=fopen(s,"rb");fread(ram,1,32768,f);fclose(f);
 assert(alignField(p,ram)&&makeActors(p));
 for(int i=0;i<2;i++){
 if(n==1&&!i){FILE*q=fopen("/tmp/livehome/raw13.rgb","rb");fread(p,2,40960,q);fclose(q);q=fopen("/tmp/livehome/ram13","rb");fread(ram,1,32768,q);fclose(q);assert(alignField(p,ram)&&makeActors(p));}
 int cx=i&&n==2?104:120,cy=i?(n==0?96:n==1?64:80):80;
 for(int y=cy-14;y<cy+8;y++)for(int x=cx-8;x<cx+8;x++){
 if(n==1&&i==1&&y==cy-14&&x==cx-8){FILE*q=fopen("/tmp/livehome/raw23.rgb","rb");fread(p,2,40960,q);fclose(q);q=fopen("/tmp/livehome/ram23","rb");fread(ram,1,32768,q);fclose(q);assert(alignField(p,ram)&&makeActors(p));}
 uint16_t c=!(i&&n==0&&y<cy-8)&&actor[y][x]?p[y*256+x]|1:0;fwrite(&c,2,1,out);
 }
 }
 }
 fclose(out);
}
