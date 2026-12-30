// Effects that can be resolved during one action, without save-state changes.
static bool healingMove(int id){
 switch(id){
 case 105:case 135:case 208:case 234:case 235:case 236:case 303:case 355:case 622:return true;
 default:return false;
 }
}
static int recoverHP(Mon*m,int amount){
 int room=maxhp(*m)-m->hp;
 if(amount>room)amount=room;
 m->hp+=amount;
 return amount;
}
static void loseHP(Mon*m,int amount){m->hp=m->hp>amount?m->hp-amount:0;}
static int hitCount(int id){
 switch(id){
 case 24:case 155:case 458:case 530:case 742:case 814:return 2;
 case 167:case 793:return 3;
 case 788:return 10;
 case 3:case 31:case 42:case 131:case 140:case 154:case 198:
 case 292:case 331:case 333:case 350:case 541:case 594:{
  int roll=rand()%20;
  return roll<7?2:roll<14?3:roll<17?4:5;
 }
 default:return 1;
 }
}
static int atLeastOne(int n){return n>0?n:1;}
static void postDamage(Mon*a,int id,int dealt){
 if(!dealt)return;
 int fraction=0;
 switch(id){
 case 71:case 72:case 138:case 141:case 202:case 409:case 532:recoverHP(a,atLeastOne(dealt/2));break;
 case 577:recoverHP(a,atLeastOne(dealt*3/4));break;
 case 36:case 66:case 528:case 543:fraction=4;break;
 case 38:case 394:case 413:case 452:case 762:fraction=3;break;
 case 457:fraction=2;break;
 case 0:loseHP(a,atLeastOne((maxhp(*a)+2)/4));break;
 case 515:a->hp=0;break;
 }
 if(fraction)loseHP(a,atLeastOne((dealt+fraction/2)/fraction));
}
static int variablePower(int id,int base,Mon*a,Mon*b,int side,int other){
 switch(id){
 case 175:case 179:{
  int v=48*a->hp/maxhp(*a);
  return v<=1?200:v<=4?150:v<=9?100:v<=16?80:v<=32?40:20;
 }
 case 284:return atLeastOne(base*a->hp/maxhp(*a));
 case 362:return b->hp*2<=maxhp(*b)?base*2:base;
 case 360:case 486:{
  int s=atLeastOne(staged(battleStat(dex[a->n].spd,a->level),changes[side][SPEED]));
  int t=atLeastOne(staged(battleStat(dex[b->n].spd,b->level),changes[other][SPEED]));
  if(id==360)return 25*t/s>=149?150:25*t/s+1;
  return s>=4*t?150:s>=3*t?120:s>=2*t?80:s>=t?60:40;
 }
 case 500:case 644:{
  int power=20;
  for(int i=0;i<NUMSTATS;i++)if(changes[side][i]>0)power+=changes[side][i]*20;
  return power;
 }
 default:return base;
 }
}
static int adjustedDamage(int id,Mon*a,Mon*b,int normal){
 switch(id){
 case 49:return 20;
 case 69:case 101:return a->level;
 case 162:return atLeastOne(b->hp/2);
 case 206:return normal>=b->hp?b->hp-1:normal;
 case 283:return b->hp>a->hp?b->hp-a->hp:0;
 case 515:return a->hp;
 default:return normal;
 }
}

// Team effects persist when switching but expire after their set number of turns.
enum TeamEffect {LIGHT_SCREEN,REFLECT,VEIL,TAILWIND,TEAM_EFFECT_COUNT};
static int teamTurns[2][TEAM_EFFECT_COUNT];
static int teamIndex(int side){return paired?side/2:side;}
static void resetTeamTurns(void){memset(teamTurns,0,sizeof teamTurns);}
static void tickTeamTurns(void){
 for(int i=0;i<2;i++)for(int j=0;j<TEAM_EFFECT_COUNT;j++)
  if(teamTurns[i][j])teamTurns[i][j]--;
}
static int effectiveSpeed(int i,int speed){
 return combatSpeed(i,speed)*(teamTurns[teamIndex(i)][TAILWIND]?2:1);
}
static int screenDamage(int other,int cat,int damage){
 int*t=teamTurns[teamIndex(other)];
 if(t[VEIL]||t[cat==1?REFLECT:LIGHT_SCREEN])return paired?damage*2/3:damage/2;
 return damage;
}
static bool teamMove(int id){
 switch(id){
 case 113:case 114:case 115:case 150:case 187:case 215:case 312:case 322:
 case 366:case 657:case 719:return true;
 default:return false;
 }
}
static bool extraMove(int id){
 return teamMove(id)||id==220||id==244||id==384||id==385||id==505||id==629;
}
static void extraEffect(int id,int side,int other,char*line){
 Mon*a=battler(side),*b=battler(other);
 int*t=teamTurns[teamIndex(side)];
 bool ok=true;
 switch(id){
 case 113:case 115:case 366:case 657:{
  int k=id==113?LIGHT_SCREEN:id==115?REFLECT:id==366?TAILWIND:VEIL;
  if(t[k]||(k==VEIL&&climate!=HAIL&&climate!=SNOW))ok=false;
  else t[k]=k==TAILWIND?4:5;
  break;
 }
 case 114:for(int i=0;i<4;i++)clearStages(i);break;
 case 150:snprintf(line,48,"Nothing happened!");return;
 case 187:
  if(a->hp<=maxhp(*a)/2||changes[side][ATT]==6)ok=false;
  else{loseHP(a,maxhp(*a)/2);changes[side][ATT]=6;}
  break;
 case 215:case 312:
  if(!teamIndex(side)&&!(paired&&format==2&&side==1)){
   for(int j=0;j<party.count;j++)conditions[j]=(struct Condition){0};
  }
  *condition(side)=(struct Condition){0};
  if(paired)*condition(side^1)=(struct Condition){0};
  break;
 case 322:
  ok=changes[side][DEF]<6||changes[side][SPD]<6;
  changes[side][DEF]=bounded(changes[side][DEF]+1);
  changes[side][SPD]=bounded(changes[side][SPD]+1);
  break;
 case 719:
  recoverHP(a,atLeastOne(maxhp(*a)/4));
  if(paired&&battler(side^1)->hp){
   Mon*ally=battler(side^1);
   recoverHP(ally,atLeastOne(maxhp(*ally)/4));
  }
  break;
 case 220:{
  int half=(a->hp+b->hp)/2;
  a->hp=half>maxhp(*a)?maxhp(*a):half;
  b->hp=half>maxhp(*b)?maxhp(*b):half;
  break;
 }
 case 244:memcpy(changes[side],changes[other],sizeof changes[side]);break;
 case 384:case 385:
  for(int j=id==384?ATT:DEF;j<=SPD;j+=2){
   int v=changes[side][j];changes[side][j]=changes[other][j];changes[other][j]=v;
  }
  break;
 case 505:case 629:ok=recoverHP(b,(maxhp(*b)+1)/2)>0;break;
 }
 snprintf(line,48,"%.15s%s",moves[id].name,ok?"!":" failed.");
}
