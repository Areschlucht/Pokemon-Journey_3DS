// Short original effects. All samples are generated once, before the frame loop.
// Each effect owns its own DSP channel and its own immutable sample range.
enum Cue {FX_POINT,FX_ACCEPT,FX_BACK,FX_PAGE,FX_STEP,FX_LAND,FX_DOOR,FX_SAVE,
          FX_ENCOUNTER,FX_STRIKE,FX_RECOVER,FX_TOTAL};
struct CueShape {int ms,hz,end,noise,gain;};
static const struct CueShape shapes[FX_TOTAL]={
 {25,930,1340,2,3100}, {66,660,1510,3,4300}, {65,880,325,3,3700},
 {35,1320,997,10,2700}, {45,135,60,63,1600}, {89,152,48,45,3800},
 {124,360,95,22,4100}, {128,810,1850,2,3600}, {160,220,1320,24,4800},
 {122,255,50,74,6600}, {105,420,940,5,3200}
};
enum {FX_RATE=16000,FX_STRIDE=2560};
static s16 *cueBank;
static ndspWaveBuf cueWaves[FX_TOTAL];
static void startAudio(void){
 // Firmware availability depends on the device. Leave gameplay fully usable
 // when libctru cannot start the DSP.
 if(R_FAILED(ndspInit()))return;
 cueBank=linearAlloc(FX_TOTAL*FX_STRIDE*sizeof(s16));
 if(!cueBank){ndspExit();return;}
 ndspSetOutputMode(NDSP_OUTPUT_STEREO);
 float mix[12]={0.72f,0.72f};
 u32 noise=0x12a4d073;
 for(int i=0;i<FX_TOTAL;i++){
  struct CueShape s=shapes[i];
  int n=s.ms*(FX_RATE/1000);
  s16 *samples=cueBank+i*FX_STRIDE;
  float ph=0,filtered=0;
  for(int j=0;j<n;j++){
   float t=(float)j/n,tail=1-t;
   float env=tail*tail*(j<24?j/24.f:1);
   ph+=(s.hz+t*(s.end-s.hz))*(6.283185307f/FX_RATE);
   noise=noise*1664525u+1013904223u;
   float white=(int)(noise>>16)/32768.f-1;
   filtered+=0.48f*(white-filtered);
   float wave=((100-s.noise)*sinf(ph)+s.noise*filtered)*.01f;
   samples[j]=(s16)(wave*env*s.gain);
  }
  DSP_FlushDataCache(samples,n*sizeof(s16));
  cueWaves[i].data_pcm16=samples;
  cueWaves[i].nsamples=n;
  ndspChnReset(i);
  ndspChnSetInterp(i,NDSP_INTERP_LINEAR);
  ndspChnSetRate(i,FX_RATE);
  ndspChnSetFormat(i,NDSP_FORMAT_MONO_PCM16);
  ndspChnSetMix(i,mix);
 }
}
static void playCue(enum Cue cue){
 if(!cueBank)return;
 ndspWaveBuf*w=cueWaves+cue;
 if(w->status==NDSP_WBUF_FREE||w->status==NDSP_WBUF_DONE)
  ndspChnWaveBufAdd(cue,w);
}
static void stopAudio(void){
 if(!cueBank)return;
 for(int i=0;i<FX_TOTAL;i++)ndspChnWaveBufClear(i);
 ndspExit();
 linearFree(cueBank);cueBank=NULL;
}
struct AudioFrame {
 enum Phase state;
 int area,walking,jump,reading,overlay,heroHP,otherHP;
 unsigned saved;
};
static struct AudioFrame audioFrame(void){
 int hp=party.slot[0].hp,opponentHP=foe.hp;
 if(paired){hp+=unit(1)->hp;opponentHP=unit(2)->hp+unit(3)->hp;}
 return (struct AudioFrame){phase,current,remain,leaping,page,bag||sailing||desk!=CLOSED,hp,opponentHP,generation};
}
static void audioEvents(struct AudioFrame was,u32 keys){
 if(!cueBank)return;
 struct AudioFrame now=audioFrame();
 if(was.saved!=now.saved)playCue(FX_SAVE);
 else if(was.area!=now.area)playCue(FX_DOOR);
 else if(was.state==WALK&&phase==COMMAND)playCue(FX_ENCOUNTER);
 else if(was.state==WALK&&was.walking&&!remain)playCue(was.jump?FX_LAND:FX_STEP);
 else if(was.reading!=page)playCue(page<0?FX_BACK:FX_PAGE);
 else if(was.state!=WALK&&phase!=WALK&&was.state!=CHOOSE&&
         (now.heroHP<was.heroHP||now.otherHP<was.otherHP))playCue(FX_STRIKE);
 else if(now.heroHP>was.heroHP&&was.state!=CHOOSE)playCue(FX_RECOVER);
 else if((keys&KEY_B)||(!now.overlay&&was.overlay)||(phase==WALK&&was.state!=WALK))playCue(FX_BACK);
 else if(keys&(KEY_TOUCH|KEY_A|KEY_X|KEY_Y|KEY_L|KEY_R))playCue(FX_ACCEPT);
 else if((phase!=WALK||now.overlay)&&(keys&(KEY_DUP|KEY_DDOWN|KEY_DLEFT|KEY_DRIGHT)))playCue(FX_POINT);
}
