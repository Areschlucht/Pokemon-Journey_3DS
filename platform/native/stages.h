enum StatIndex {ATT,DEF,SPA,SPD,SPEED,ACC,EVA,NUMSTATS};
static int changes[4][NUMSTATS];
static const struct Effect {signed char amount[NUMSTATS];} effects[1000]={
 [14]={{2}},[28]={{[ACC]=-1}},[39]={{[DEF]=-1}},[43]={{[DEF]=-1}},
 [45]={{-1}},[74]={{1,0,1}},[81]={{[SPEED]=-2}},[96]={{1}},
 [97]={{[SPEED]=2}},[103]={{[DEF]=-2}},[104]={{[EVA]=1}},
 [106]={{0,1}},[107]={{[EVA]=2}},[108]={{[ACC]=-1}},[110]={{0,1}},
 [111]={{0,1}},[112]={{0,2}},[133]={{[SPD]=2}},[134]={{[ACC]=-1}},
 [148]={{[ACC]=-1}},[151]={{0,2}},[159]={{1}},[178]={{[SPEED]=-2}},
 [184]={{[SPEED]=-2}},[204]={{-2}},[230]={{[EVA]=-2}},[297]={{-2}},
 [313]={{[SPD]=-2}},[319]={{[SPD]=-2}},[334]={{0,2}},[336]={{1}},
 [339]={{1,1}},[347]={{0,0,1,1}},[349]={{1,0,0,0,1}},[397]={{[SPEED]=2}},
 [417]={{[SPA]=2}},[445]={{[SPA]=-2}},[468]={{1,0,0,0,0,1}},[483]={{0,0,1,1,1}},
 [489]={{1,1,0,0,0,1}},[504]={{2,-1,2,-1,2}},[508]={{1,0,0,0,2}},
 [526]={{1,0,1}},[568]={{-1,0,-1}},[589]={{-1}},[608]={{-1}},
};
static int bounded(int v){return v>6?6:v< -6?-6:v;}
static void clearStages(int side){memset(changes[side],0,sizeof changes[side]);}
static bool stageMove(int id){
 for(int i=0;i<NUMSTATS;i++)if(effects[id].amount[i])return true;
 return false;
}
static bool changeStats(int side,int other,int id){
 bool changed=false;
 for(int i=0;i<NUMSTATS;i++){
  int delta=effects[id].amount[i];
  int target=delta<0&&id!=504?other:side;
  int*value=&changes[target][i];
  int next=bounded(*value+delta);
  if(*value!=next)changed=true;
  *value=next;
 }
 return changed;
}
static int accuracyFor(int side,int other,int base){
 int v=bounded(changes[side][ACC]-changes[other][EVA]);
 return v<0?base*3/(3-v):base*(3+v)/3;
}

static bool applyStages(int side,int id){return changeStats(side,!side,id);}
static int hitRate(int side,int base){return accuracyFor(side,!side,base);}
