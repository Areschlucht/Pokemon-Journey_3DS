static bool quitting,saveError;
static int quitTap(int x,int y){
 if(x<22||x>=298||y<54||y>=222||(y-54)%56>=46)return 0;
 return 1+(y-54)/56;
}
static bool quitAction(int action){
 if(action==1){
  if(savePosition())return true;
  saveError=true;
 }else if(action==2)quitting=false;
 return action==3;
}
static void quitView(void){
 Color*b=*menu;backdrop(b);
 ribbon(b,8,6,304,36);
 caption(b,18,15,saveError?"Save failed. Try again?":"Leave the game?",1);
 const char*names[]={"A   Save and quit","B   Keep playing","X   Quit without saving"};
 for(int i=0;i<3;i++){
  atlasBox(b,22,54+i*56,276,46,cream);
  label(b,35,68+i*56,names[i],i==2?red:ink);
 }
}
