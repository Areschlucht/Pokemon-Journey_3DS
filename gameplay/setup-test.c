#include "libretro.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>
int frame;
void logger(enum retro_log_level l,const char *fmt,...){va_list v;va_start(v,fmt);vfprintf(stderr,fmt,v);va_end(v);}
bool env(unsigned c,void *d){
 switch(c){
 case 9:case 30:case 31:*(char**)d=".";return true;
 case 10:fprintf(stderr,"fmt %d\n",*(int*)d);return true;
 case 27:((struct retro_log_callback*)d)->log=logger;return true;
 case 15:{struct retro_variable *v=d;
 if(!strcmp(v->key,"citra_graphics_api")){v->value="Software";return true;}
 return false;}
 case 52:*(unsigned*)d=2;return true;
 default:return false;
 }}
uint16_t pixels[160][256];int key;
void video(const void*p,unsigned w,unsigned h,size_t pitch){if(p)for(int y=0;y<160;y++)memcpy(pixels[y],(const char*)p+pitch*y,480);}
void audio(int16_t l,int16_t r){}
size_t batch(const int16_t*d,size_t n){return n;}
void poll(){}
int16_t input(unsigned p,unsigned d,unsigned i,unsigned k){return k==key;}
#include <assert.h>
enum {KEY_LEFT=6,KEY_RIGHT=7,KEY_UP=4,KEY_DOWN=5,KEY_A=8,KEY_B=16,KEY_L=10,KEY_R=11,KEY_START=3};
#include "journey-battle.h"
static void step(int n,int x,int y){
 for(int i=0;i<n;i++){
  struct JourneySetup next=journeyPage(&pixels[0][0]);
  if(next.page!=setup.page||next.theme!=setup.theme)setupTarget=-1;
  setup=next;
  key=setupInput(!i&&x>=0,x,y,false);
  if(!key)key=-1;
  retro_run();
 }
}
static void snap(char*name){
 FILE*f=fopen(name,"wb");fwrite(pixels,1,sizeof pixels,f);fclose(f);
 fprintf(stdout,"%s %d %d %x\n",name,setup.page,setup.row,setup.theme);fflush(stdout);
}

int main(int argc,char**argv){
retro_set_environment(env);retro_set_video_refresh(video);retro_set_audio_sample(audio);retro_set_audio_sample_batch(batch);retro_set_input_poll(poll);retro_set_input_state(input);
if(argc!=2)return 2;
retro_init();FILE*f=fopen(argv[1],"rb");void*mem=malloc(33554432);
if(!f||!mem||fread(mem,1,33554432,f)!=33554432)return 3;
fclose(f);
struct retro_game_info g={.path=argv[1],.data=mem,.size=33554432};if(!retro_load_game(&g))return 1;

step(325,-1,0);snap("start.rgb");
for(int i=0;i<8&&setup.page!=RULE_PAGE;i++)step(65,118,60);
snap("rules.rgb");assert(setup.page==RULE_PAGE);
step(35,62,49);snap("catch.rgb");
step(35,206,49);snap("toggle.rgb");
step(35,150,49);
for(int i=0;i<5;i++){step(45,221,10);snap("next.rgb");assert(setup.page==(i==4?QUESTION_PAGE:RULE_PAGE));}
step(110,151,145);snap("oakstart.rgb");
for(int i=0;i<20&&setup.page!=TRAINER_PAGE;i++){step(72,113,142);snap("dialog.rgb");}
assert(setup.page==TRAINER_PAGE);step(32,144,52);snap("gender.rgb");
step(32,219,52);snap("girlsetup.rgb");assert(setup.theme==0xd1c9&&setup.row==1);
step(40,190,108);snap("confirm.rgb");
step(40,190,108);snap("confirm2.rgb");
assert(setup.page==QUESTION_PAGE);
step(100,148,144);snap("after.rgb");
retro_unload_game();retro_deinit();free(mem);}
