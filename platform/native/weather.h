// Weather is local to one battle. Both sides share one countdown.
enum Climate { FAIR, SUN, RAIN, SAND, HAIL, SNOW };
static int climate,weatherTurns;
static int forecast(int move){
 switch(move){
 case 241:return SUN;
 case 240:return RAIN;
 case 201:return SAND;
 case 258:return HAIL;
 case 809:return SNOW;
 default:return FAIR;
 }
}
static bool setWeather(int w){
 if(!w||climate==w)return false;
 climate=w;weatherTurns=5;return true;
}
static void tickWeather(void){
 if(weatherTurns&&!--weatherTurns)climate=FAIR;
}
