static bool atlasFrame=true,showRate;
static unsigned displayedRate;
static void countPresented(void){
 static uint64_t start;
 static unsigned frames;
 uint64_t now=osGetTime();
 if(!start||now<start||now-start>2500){start=now;frames=0;displayedRate=0;return;}
 frames++;
 if(now-start>=1000){displayedRate=(frames*1000+(now-start)/2)/(now-start);frames=0;start=now;}
}
static const char *atlasWords[][12]={
 {"Settings","Language","English","On","Off","Back","Zoom","Center","Menu","Viridian City","Map","Interface language"},
 {"Opzioni","Lingua","Italiano","Sì","No","Indietro","Zoom","Centra","Menu","Smeraldopoli","Mappa","Lingua interfaccia"},
 {"Opciones","Idioma","Español","Sí","No","Volver","Zoom","Centrar","Menú","Ciudad Verde","Mapa","Idioma de interfaz"},
 {"Options","Langue","Français","Oui","Non","Retour","Zoom","Centrer","Menu","Jadielle","Carte","Langue des menus"},
 {"Optionen","Sprache","Deutsch","An","Aus","Zurück","Zoom","Mitte","Menü","Vertania City","Karte","Menüsprache"}
};
static int atlasLang,atlasRow,atlasScale=1,atlasX,atlasY;
static bool atlasOpen,atlasFollow=true,atlasTexOK,atlasRelease;
static unsigned atlasId,atlasPrev;
static C3D_Tex atlasTex;
static uint16_t *atlasBuf;
#define ATLASFILE "sdmc:/3ds/JourneyPlay/interface.cfg"
static void atlasPrefs(bool write){
 FILE *f=fopen(ATLASFILE,write?"wb":"rb");
 if(!f)return;
 if(write){fputc(atlasLang,f);fputc(fieldEnabled,f);fputc(atlasShadows,f);fputc(atlasFrame,f);fputc(showRate,f);}
 else{int n=fgetc(f);if(n>=0&&n<5)atlasLang=n;fieldEnabled=fgetc(f)==1;atlasShadows=fgetc(f)!=0;atlasFrame=fgetc(f)!=0;showRate=fgetc(f)==1;}
 fclose(f);
}
static void atlasInit(void){
 atlasPrefs(false);
 atlasBuf=linearMemAlign(512*240*2,128);
 atlasTexOK=atlasBuf&&C3D_TexInit(&atlasTex,512,256,GPU_RGB565);
 if(atlasTexOK)C3D_TexSetFilter(&atlasTex,GPU_NEAREST,GPU_NEAREST);
}
static void atlasDone(void){
 if(atlasTexOK)C3D_TexDelete(&atlasTex);
 if(atlasBuf)linearFree(atlasBuf);
}
static int atlasSpan(void){
 int n=mapW*184>mapH*216?mapW:(mapH*216+183)/184;
 return n/atlasScale;
}
#include "atlas-art.h"
static const char *atlasExtra[][6]={
 {"Pin","Recall","Frame","Shadows","Map","Options"},
 {"Segna","Torna","Cornice","Ombre","Mappa","Opzioni"},
 {"Marca","Volver","Marco","Sombras","Mapa","Opciones"},
 {"Point","Retour","Cadre","Ombres","Carte","Options"},
 {"Marke","Abruf","Rahmen","Schatten","Karte","Optionen"}
};
static uint32_t pinMap;
static int pinX,pinY;
static void atlasDraw(Color*b){
 const char **s=atlasWords[atlasLang],**e=atlasExtra[atlasLang];
 backdrop(b);
 atlasBox(b,4,4,231,194,mint);rect(b,6,6,227,190,cream);
 if(atlasOpen){
  rect(b,37,12,164,14,rust);ribbon(b,48,5,142,24);
  caption(b,119-4*strlen(e[5]),9,e[5],1);
  const char *keys[]={"3D Voxel","Shaders",s[1],"Zoom",e[2],"FPS",s[5]};
  const char *values[]={s[fieldEnabled?3:4],fieldEnabled?s[atlasShadows?3:4]:"--",s[2],atlasScale==1?"1x":atlasScale==2?"2x":"4x",s[atlasFrame?3:4],s[showRate?3:4],""};
  for(int i=0;i<7;i++){
   int y=32+23*i,sel=i==atlasRow;
   if(sel)ribbon(b,12,y,215,22);else rect(b,18,y+22,202,1,mint);
   if(i==1){
    Color link=fieldEnabled?(sel?paper:pine):0x8410;
    rect(b,22,y,2,13,link);rect(b,22,y+12,9,2,link);
    if(!fieldEnabled){label(b,36,y+4,keys[i],link);label(b,140,y+4,"--",link);continue;}
   }
   caption(b,i==1?36:19,y+4,keys[i],sel);
   label(b,140,y+4,values[i],sel?paper:pine);
   if(sel&&i<6){label(b,124,y+4,"<",paper);label(b,215,y+4,">",paper);}
  }
 }else if(fieldVisible){
  if(atlasId!=mapId){atlasId=mapId;atlasFollow=true;atlasScale=1;}
  if(atlasFollow){atlasX=atlasScale==1?mapW/2:fieldOX+120;atlasY=atlasScale==1?mapH/2:fieldOY+80;}
  int span=atlasSpan();
  int xs[216];for(int x=0;x<216;x++)xs[x]=atlasX+(x-108)*span/216;
  for(int y=0;y<184;y++){
   int j=atlasY+(y-92)*span/216;
   for(int x=0;x<216;x++){
    int i=xs[x];b[(y+9)*512+x+11]=(i>=0&&i<mapW&&j>=0&&j<mapH)?tones[2][mapArt[j*mapW+i]]:mint;
   }
  }
  int x=119+(fieldOX+120-atlasX)*216/span,y=101+(fieldOY+80-atlasY)*216/span;
  if(atlasFrame){
   int w=120*216/span,h=80*216/span;
   for(int sign=-1;sign<=1;sign+=2){
    int u=x+sign*w,v=y+sign*h;
    if(v>=9&&v<193)for(int j=11;j<227;j++)if(abs(j-x)<=w)b[v*512+j]=paper;
    if(u>=11&&u<227)for(int j=9;j<193;j++)if(abs(j-y)<=h)b[j*512+u]=paper;
   }
  }
  if(pinMap==mapId){
   int u=119+(pinX-atlasX)*216/span,v=101+(pinY-atlasY)*216/span;
   if(u>=20&&u<218&&v>=26&&v<192)icon(b,u-9,v-17,2);
  }
  drawTrainer(b,x,y);
 }else caption(b,59,93,"Pokémon Journey",0);
 ribbon(b,4,201,231,35);
 caption(b,12,210,fieldVisible?((mapId==0x928a7cc||mapId==0x9218a3c)?s[9]:(shopLocation&&*shopLocation?shopLocation:s[10])):"Journey",1);
 if(showRate){
  char rate[16];snprintf(rate,sizeof rate,"%u FPS",displayedRate);
  rect(b,168,205,60,25,rust);label(b,172,210,rate,paper);
 }else label(b,174,210,fieldVisible&&fieldEnabled?"Voxel":"2D",paper);
 static const char *opt[]={"Option","Opz.","Opc.","Option","Option"};
 static const char *back[]={"Back","Esci","Atrás","Retour","Zurück"};
 static const char *center[]={"Center","Centra","Centro","Centre","Mitte"};
 const char *buttons[]={e[4],s[8],e[0],e[1],"Zoom",center[atlasLang],back[atlasLang],opt[atlasLang]};
 for(int i=0;i<8;i++){
  int y=3+24*i,active=i==(atlasOpen?7:0);
  bool disabled=(i>=2&&i<=5&&!fieldVisible)||(i==3&&pinMap!=mapId);
  if(active)ribbon(b,239,y,80,23);else atlasBox(b,242,y,77,23,themes[boy].row);
  rect(b,244,y+2,21,19,active?gold:mint);icon(b,245,y+2,i);
  if(disabled)label(b,267,y+3,buttons[i],0x8410);
  else caption(b,267,y+3,buttons[i],active);
 }
 for(int i=0;i<2;i++){
  int x=242+i*39;atlasBox(b,x,200,37,36,cream);
  for(int j=-8;j<=8;j++)rect(b,x+17+(i?1:-1)*(4-abs(j)),218+j,5,1,rust);
 }
}
#undef ink
#undef cream
#undef gold
#undef rust
#undef pine
#undef mint
#undef boy
static void journeyPanel(struct GUIFont* font){
 (void)font;
 if(!atlasTexOK)return;
 static int last[24];
 static bool valid;
 static uint16_t pixels[20][16];
 static unsigned char mask[20][16];
 int state[24]={atlasOpen,atlasRow,atlasLang,atlasScale,atlasX,atlasY,atlasFollow,atlasFrame,
  fieldVisible,fieldEnabled,fieldOX,fieldOY,mapId,atlasShadows,journeyBlue,pinMap,pinX,pinY,
  trainerReady,showRate,showRate?displayedRate:0,setup.page==TITLE_PAGE};
 if(!valid||memcmp(last,state,sizeof state)||(trainerReady&&
    (memcmp(pixels,trainerPixels,sizeof pixels)||memcmp(mask,trainerMask,sizeof mask)))){
 valid=true;memcpy(last,state,sizeof state);
 memcpy(pixels,trainerPixels,sizeof pixels);memcpy(mask,trainerMask,sizeof mask);
 if(setup.page==TITLE_PAGE){
  static const char version[]="Port v0.1.0-alpha";
  memset(atlasBuf,0,512*240*sizeof *atlasBuf);
  label(atlasBuf,312-8*(sizeof version-1),218,version,0xdefb);
 }else atlasDraw(atlasBuf);
 GSPGPU_FlushDataCache(atlasBuf,512*240*2);
 C3D_SyncDisplayTransfer((u32*)atlasBuf,GX_BUFFER_DIM(512,240),atlasTex.data,GX_BUFFER_DIM(512,256),
 GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGB565)|GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB565)|GX_TRANSFER_OUT_TILED(1)|GX_TRANSFER_FLIP_VERT(1));
 }
 _guiPrepare();ctrActivateTexture(&atlasTex);
 ctrAddRectEx(0xffffffff,0,0,320,240,0,0,320,240,0);ctrFlushBatch();_guiFinish();
}
static void atlasZoom(int d){
 atlasScale=d>0?(atlasScale==4?1:atlasScale*2):(atlasScale==1?4:atlasScale/2);
}
static void atlasInput(uint32_t *keys,bool fresh,int x,int y){
 unsigned down=*keys&~atlasPrev;atlasPrev=*keys;
 if(atlasRelease){
  atlasRelease=(*keys&(KEY_A|KEY_B|KEY_LEFT|KEY_RIGHT|KEY_UP|KEY_DOWN|KEY_TOUCH|KEY_L|KEY_R|KEY_SELECT))!=0;
  *keys=0;return;
 }
 if(fresh&&x>=239&&y>=3&&y<195){
  int i=(y-3)/24;*keys=0;
  if(i==7){atlasOpen=!atlasOpen;atlasRow=0;return;}
  if(i==6){if(!atlasOpen)*keys=KEY_B;atlasOpen=false;return;}
  if(i==1)*keys=KEY_START;
  if(i>=2&&i<=5&&(!fieldVisible||(i==3&&pinMap!=mapId)))return;
  atlasOpen=false;
  if(i==2){pinMap=mapId;pinX=atlasFollow?fieldOX+120:atlasX;pinY=atlasFollow?fieldOY+80:atlasY;}
  if(i==3){atlasFollow=false;atlasX=pinX;atlasY=pinY;atlasScale=2;}
  if(i==4)atlasZoom(1);
  if(i==5){atlasFollow=true;atlasScale=2;}
  return;
 }
 if(!atlasOpen){
  if(fieldVisible && (*keys&(KEY_L|KEY_R))==(KEY_L|KEY_R)){
   if(down&KEY_UP)atlasScale=atlasScale==4?1:atlasScale*2;
   if(down&KEY_DOWN){atlasFollow=true;atlasScale=2;}
   if(down&KEY_LEFT){pinMap=mapId;pinX=atlasFollow?fieldOX+120:atlasX;pinY=atlasFollow?fieldOY+80:atlasY;}
   if((down&KEY_RIGHT)&&pinMap==mapId){atlasFollow=false;atlasX=pinX;atlasY=pinY;atlasScale=2;}
   *keys&=~(KEY_L|KEY_R|KEY_UP|KEY_DOWN|KEY_LEFT|KEY_RIGHT);
  }
  static int sx,sy,age;
  static bool tracking;
  if(fresh){tracking=!fieldVisible&&x<228;sx=x;sy=y;age=0;}
  if(tracking){
   if(fieldVisible||(*keys&~KEY_TOUCH))tracking=false;
   else if(!(*keys&KEY_TOUCH)){*keys|=KEY_A;tracking=false;}
   else if(abs(x-sx)>16||abs(y-sy)>16){
    *keys|=abs(x-sx)>abs(y-sy)?(x>sx?KEY_RIGHT:KEY_LEFT):(y>sy?KEY_DOWN:KEY_UP);
    tracking=false;
   }else if(++age>=28){*keys|=KEY_B;tracking=false;}
  }
  if(!fresh)return;
  if(x>=242&&y>=200&&y<236&&fieldVisible)atlasZoom(x>=281?1:-1);
  else if(fieldVisible&&x>=11&&x<227&&y>=9&&y<193){
   int span=atlasSpan(),a=atlasX+(x-119)*span/216,b=atlasY+(y-101)*span/216;
   if(a>=0&&a<mapW&&b>=0&&b<mapH){atlasX=a;atlasY=b;atlasFollow=false;atlasScale=2;}
  }
  return;
 }
 *keys=0;
 if(down&KEY_UP)atlasRow=(atlasRow+6)%7;
 if(down&KEY_DOWN)atlasRow=(atlasRow+1)%7;
 if(!fieldEnabled&&atlasRow==1)atlasRow=down&KEY_UP?0:2;
 int d=down&KEY_LEFT?-1:down&(KEY_RIGHT|KEY_A)?1:0;
 if(fresh&&x>=12&&x<227&&y>=32&&y<193){if(!fieldEnabled&&(y-32)/23==1)return;atlasRow=(y-32)/23;d=x>=113&&x<138?-1:1;}
 if(fresh&&x>=242&&y>=200&&y<236&&atlasRow!=6)d=x>=281?1:-1;
 if((down&KEY_B)||(atlasRow==6&&((down&KEY_A)||(fresh&&d)))){atlasOpen=false;atlasRelease=true;return;}
 if(!d||atlasRow==6)return;
 if(!atlasRow)fieldEnabled=!fieldEnabled;
 if(atlasRow==2)atlasLang=(atlasLang+d+5)%5;
 if(atlasRow==3)atlasZoom(d);
 if(atlasRow==5)showRate=!showRate;
 if(atlasRow==4)atlasFrame=!atlasFrame;
 if(atlasRow==1&&fieldEnabled)atlasShadows=!atlasShadows;
 atlasPrefs(true);
}
