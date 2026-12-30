#define FIELD_PATH "field.bin"
#include "field.h"
int main(){
 uint16_t out[40960]={0},p[40960];uint8_t ram[32768];
 for(int i=13;i<=33;i++){
 char name[256];sprintf(name,"/tmp/livehome/raw%d.rgb",i);FILE*f=fopen(name,"rb");fread(p,2,40960,f);fclose(f);
 sprintf(name,"/tmp/livehome/ram%d",i);f=fopen(name,"rb");fread(ram,1,32768,f);fclose(f);
 if(alignField(p,ram)&&makeActors(p)){
 fieldRender(out,p);printf("%d %d %d\n",i,fieldOX,fieldOY);
 sprintf(name,"/tmp/field%d.rgb",i);f=fopen(name,"wb");fwrite(out,2,40960,f);fclose(f);
 }
 }
}
