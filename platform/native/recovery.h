static const int centers[]={261,268,274,281,288,307,320,330,341,349,357,373,375,382,385,392,396,404,411,416,333};
static unsigned checkpoint,entrance,ropesUsed;
static unsigned centerIndex(int k){
 for(unsigned i=0;i<sizeof centers/sizeof *centers;i++)if(centers[i]==k)return i+1;
 return 0;
}
static bool returnToCenter(void){
 if(checkpoint&&checkpoint<=sizeof centers/sizeof *centers){
  int k=centers[checkpoint-1];
  const struct Link*l=links+areas[k].start;
  if(moveMap(k,l->x,l->y-1,0,false)){entrance=0;return true;}
 }
 home();entrance=0;return false;
}
static bool ropeArea(int k){
 switch(k){
 case 6:case 7:case 41:case 43:case 64:case 77:case 86:case 88:case 93:case 100:
 case 102:case 103:case 114:case 115:case 120:case 127:case 138:case 140:case 162:return true;
 default:return false;
 }
}
static void rememberEntry(int from,int link){
 if(from>=188&&from<=252)entrance=ropeArea(current)?link+1:0;
 if(current>=188)entrance=0;
}
static bool useRope(void){
 if(!entrance||entrance>sizeof links/sizeof *links||current>=188||current<5)return false;
 const struct Link*l=links+entrance-1;
 if(l->type||!ropeArea(l->target))return false;
 for(int k=188;k<=252;k++){
  const struct Area*a=areas+k;
  if(l<links+a->start||l>=links+a->start+a->count)continue;
  if(!moveMap(k,l->x,l->y+1,1,false))return false;
  entrance=0;ropesUsed++;notifyUser("Used an Escape Rope");return true;
 }
 return false;
}
