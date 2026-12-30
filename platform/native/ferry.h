// Port-specific unlock until Journey's ticket events are supported.
static const struct FerryStop {int area,x,y;const char*name;} ports[]={
 {9,32,7,"Vermilion"},{389,8,4,"One Island"},{394,8,4,"Two Island"},
 {421,8,4,"Three Island"},{408,8,4,"Four Island"},{413,8,4,"Five Island"},
 {418,8,4,"Six Island"},{384,8,4,"Seven Island"},
 {186,8,4,"Birth Island"},{187,8,4,"Navel Rock"}
};
static bool sailing;
static int destination;
static int portIndex(void){
 for(int i=0;i<10;i++)if(current==ports[i].area)return i;
 return -1;
}
static bool ferryAvailable(void){return beaten(1001)&&portIndex()>=0&&!remain&&page<0;}
static bool sailTo(int i){
 if((unsigned)i>=10||!ferryAvailable()||i==portIndex())return false;
 const struct FerryStop*p=ports+i;
 if(!moveMap(p->area,p->x,p->y,0,false))return false;
 sailing=false;notifyUser(p->name);return true;
}
static void ferryView(Color*b){
 ribbon(b,8,5,304,29);caption(b,16,11,"Choose a destination",1);
 for(int i=0;i<10;i++){
  int x=8+i%2*155,y=39+i/2*30;
  if(i==destination)ribbon(b,x,y,149,28);else atlasBox(b,x,y,149,28,cream);
  label(b,x+10,y+6,ports[i].name,i==destination?paper:i==portIndex()?0x8410:ink);
 }
 ribbon(b,100,196,120,38);caption(b,126,207,"B  Back",1);
}
#ifdef __3DS__
static bool ferryTap(unsigned down){
 if(!(down&KEY_TOUCH))return false;
 touchPosition t;hidTouchRead(&t);
 return t.px>=106&&t.px<214&&t.py>=76&&t.py<108;
}
static void ferryInput(unsigned down){
 if(down&KEY_B){sailing=false;return;}
 if(down&KEY_TOUCH){
  touchPosition t;hidTouchRead(&t);
  int x=t.px-8,y=t.py-39;
  if(t.py>=196&&t.px>=100&&t.px<220)sailing=false;
  else if(x>=0&&x<304&&x%155<149&&y>=0&&y<150&&y%30<28)sailTo(y/30*2+x/155);
  return;
 }
 if(down&KEY_A){sailTo(destination);return;}
 int delta=down&KEY_LEFT?-1:down&KEY_RIGHT?1:down&KEY_UP?-2:down&KEY_DOWN?2:0;
 destination=(destination+10+delta)%10;
}
#endif
