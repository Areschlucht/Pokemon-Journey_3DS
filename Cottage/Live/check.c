#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "cottages.h"
int main(int argc,char **argv){
 for(int i=1;i<argc;i++){uint16_t p[40960];char path[256];sprintf(path,"/tmp/%s.rgb",argv[i]);FILE*f=fopen(path,"rb");if(!f)continue;
 fread(p,2,40960,f);fclose(f);int n=drawCottages(p);printf("%s %d\n",argv[i],n);
 sprintf(path,"/tmp/%sNew.rgb",argv[i]);f=fopen(path,"wb");fwrite(p,2,40960,f);fclose(f);}
}
