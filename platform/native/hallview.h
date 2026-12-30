static void showHall(void){
 Color*b=*menu;backdrop(b);
 rect(*fight,0,0,240,160,0xd75c);
 const struct Champions*t=hall.teams+hallIndex;
 char s[44];
 ribbon(b,8,6,304,29);
 snprintf(s,sizeof s,"Hall of Fame    No. %u",(unsigned)hall.total-hallIndex);
 caption(b,17,12,s,1);
 for(int i=0;i<t->count;i++){
  int x=8+i%2*155,y=41+i/2*50;
  atlasBox(b,x,y,149,46,cream);
  label(b,x+10,y+5,dex[t->n[i]].name,ink);
  snprintf(s,sizeof s,"Lv %d",t->level[i]);
  label(b,x+10,y+24,s,ink);
  monster(t->n[i],0,8+80*(i%3),7+78*(i/3));
 }
 for(int y=0;y<160;y++)memcpy(scene[y],fight[y],480);
 for(int i=0;i<3;i++){
  ribbon(b,8+104*i,195,96,39);
  caption(b,26+104*i,206,i==0?"Newer":i==1?"Back":"Older",1);
 }
}
static void hallTurn(int delta){
 if(!hallCount())return;
 hallIndex=(hallIndex+hallCount()+delta)%hallCount();
}
#ifdef __3DS__
static bool hallInput(unsigned down){
 if(phase!=ROSTER||!hallCount())return false;
 touchPosition t={0};if(down&KEY_TOUCH)hidTouchRead(&t);
 if(!hallOpen){
  if(!(down&KEY_L)&&!(t.px>=165&&t.px<312&&t.py>=6&&t.py<35))return false;
  hallIndex=0;hallOpen=true;return true;
 }
 if(down&KEY_B)hallOpen=false;
 else if(down&(KEY_DLEFT|KEY_L))hallTurn(-1);
 else if(down&(KEY_DRIGHT|KEY_R))hallTurn(1);
 else if(t.py>=195&&t.py<234&&t.px>=8&&t.px<312&&(t.px-8)%104<96){
  int delta=(t.px-8)/104-1;
  if(delta)hallTurn(delta);else hallOpen=false;
 }
 return true;
}
#endif
