enum Phase {WALK,CHOOSE,COMMAND,ATTACK,SUPPLY,SWITCH,ROSTER,RESULT,TARGET};
static enum Phase phase;
#include "stages.h"
static int cursor,pauseSteps;
static Mon foe;
static int rival=-1,enemyIndex;
static char message[2][48];
#define STARTERS (int)(sizeof starters/sizeof *starters)
static void panel(enum Phase p){phase=p;cursor=0;}
static void announce(const char*a,const char*b){
 snprintf(message[0],48,"%.26s",a);snprintf(message[1],48,"%.26s",b);
}

static bool paired;
static int active;
static Mon*battler(int i);
#include "conditions.h"
static const char pairWarning[]="Need two healthy allies";
static void beginPair(int i,Mon left,Mon right);
static bool readyPair(void){
 if(format==2)return true;
 for(int i=1;i<party.count;i++)if(party.slot[i].hp)return true;
 return false;
}
static Mon member(struct Member next){
 Mon foe=createMon(next.n,next.level);

 if(next.move[0]){
  memset(foe.move,0,sizeof foe.move);
  memset(foe.pp,0,sizeof foe.pp);
  for(int j=0;j<4;j++){
   int m=next.move[j];
   if(m>0&&m<1000&&moves[m].pp)learnMove(&foe,m);
  }
 }
 return foe;
}
static int staged(int s,int stage);
#include "effects.h"
#include "abilities.h"
static void sendNext(void){
 const struct Rival*r=rosterFor(duels[rival].tid);
 foe=member(r->team[enemyIndex++]);
 clearStages(1);*condition(1)=(struct Condition){0};
 onEntry(1);if(enemyIndex==1)onEntry(0);
 snprintf(message[0],48,"%.14s sent out",r->name);
 snprintf(message[1],48,"%.14s Lv%d",dex[foe.n].name,foe.level);
 panel(COMMAND);
}
static void challenge(int i){
 const struct Rival*r=rosterFor(duels[i].tid);
 if(duels[i].pair||(format&&r->count>=2&&readyPair())){
  if(!readyPair()){notifyUser(pairWarning);return;}
  beginPair(i,member(r->team[0]),member(r->team[1]));return;
 }
 resetTeamTurns();resetOpponents();rival=i;enemyIndex=0;
 clearStages(0);
 sendNext();
}
static bool spotted(void){
 if(!party.count||phase!=WALK||page>=0)return false;
 for(unsigned i=0;i<sizeof people/sizeof *people;i++){
  const struct Person*p=people+i;
  if((duels[i].pair&&!readyPair())||p->text.area!=current||!duels[i].sight||beaten(duels[i].tid))continue;
  int d=p->face,x=p->text.x,y=p->text.y;
  for(int j=0;j<duels[i].sight;j++){
   x+=vx[d];y+=vy[d];
   if(!validTile(current,x,y))break;
   if(x==px/16&&y==py/16){dir=d^1;talk(i);return true;}
   if((solid[y*areas[current].w+x]&3)||personAt(x,y)>=0||itemAt(x,y)>=0)break;
  }
 }
 return false;
}
static void chooseStarter(int i){
 clearConditions();party.count=1;party.balls+=5;party.potions+=3;
 party.slot[0]=createMon(starters[i],5);
 int type=dex[starters[i]].t1;victories[125]=(victories[125]&~12)|(type==12?4:type==13?8:0);
 panel(WALK);notifyUser("Partner ready!  L: Party");
 if(current==256){page=WELCOME_PAGE;endPage=page+1;talking=personAt(6,3);}
}
static void startBattle(int n,int level){
 resetTeamTurns();resetOpponents();rival=-1;foe=createMon(n,level);
 clearStages(0);clearStages(1);
 onEntry(0);onEntry(1);
 char line[48];snprintf(line,48,"Wild %s appeared!",dex[n].name);
 announce(line,"Choose an action.");panel(COMMAND);
}
static Mon rollWild(const struct Encounter*e){
 int pick=rand()%100;
 static const int thresholds[]={20,40,50,60,70,80,85,90,94,98,99,100};
 int j=0;while(pick>=thresholds[j])j++;
 struct Pick p=e->slots[j];return createMon(p.n,p.lo+rand()%(p.hi+1-p.lo));
}
static void encounter(void){
 if(!party.count||phase!=WALK)return;
 if(pauseSteps){pauseSteps--;return;}
 if(current>=(int)(sizeof wild/sizeof *wild))return;
 const struct Encounter*e=wild+current;
 int i=py/16*areas[current].w+px/16;
 if(!e->rate||!(grass[e->offset+i/8]&(1<<(i%8)))||rand()%160>=e->rate)return;
 if(format&&readyPair()){
  Mon a=rollWild(e),b=rollWild(e);
  beginPair(-1,a,b);
 }else{
  Mon m=rollWild(e);startBattle(m.n,m.level);
 }
}
static int typeFactor(int a,int d){
 // Two represents ordinary damage.
 static const unsigned char strong[][6]={
 [2]={1,6,9,16,18},[3]={2,7,13},[4]={13,19},[5]={4,6,9,11,14},
 [6]={3,7,11,16},[7]={13,15,18},[8]={8,15},[9]={6,16,19},
 [11]={7,9,13,16},[12]={5,6,11},[13]={5,6,12},[14]={3,12},
 [15]={2,4},[16]={3,5,13,17},[17]={17},[18]={8,15},[19]={2,17,18}};
 static const unsigned char weak[20][8]={
 [1]={6,9},[2]={3,4,7,15,19},[3]={6,9,14},[4]={4,5,6,8},[5]={7,13},[6]={2,5,9},
 [7]={2,3,4,8,9,11,19},[8]={18},[9]={9,11,12,14},[11]={6,11,12,17},
 [12]={12,13,17},[13]={3,4,7,9,11,13,17},[14]={13,14,17},[15]={9,15},
 [16]={9,11,12,16},[17]={9},[18]={2,18,19},[19]={4,9,11}};
 if(!a||!d||a>19||d>19)return 2;
 if(((a==1||a==2)&&d==8)||(a==4&&d==9)||(a==5&&d==3)||(a==8&&d==1)||(a==14&&d==5)||(a==15&&d==18)||(a==17&&d==19))return 0;
 for(int i=0;i<6;i++)if(strong[a][i]==d)return 4;
 for(int i=0;i<8;i++)if(weak[a][i]==d)return 1;
 return 2;
}
static int staged(int s,int stage){return stage<0?s*2/(2-stage):s*(2+stage)/2;}

static bool boosted[4];
static bool support(int id){
 return id==182||id==197||id==270||id==266||id==476||id==501||id==469;
}
enum { TELEPORT_MOVE=100 };
static void battleTeleport(Mon*m,int side,int slot){
 spendPP(m,slot,side,0);
 bool enemy=side>=(paired?2:1);
 if(rival>=0){
  snprintf(message[enemy],48,"Teleport failed.");
  return;
 }
 paired=false;active=0;pauseSteps=6;panel(WALK);
 notifyUser(enemy?"Wild foe teleported away":"Teleported away safely");
}
static bool canStrike(Mon*m,int i){
 int id=m->move[i];
 return m->pp[i]>0&&(id==TELEPORT_MOVE||extraMove(id)||forecast(id)||moves[id].power||directCondition(id)||id==156||healingMove(id)||stageMove(id)||(paired&&support(id)));
}
static int firstMove(Mon*m){
 for(int i=0;i<4;i++)if(canStrike(m,i))return i;
 return -1;
}
static void impact(Mon*a,Mon*b,int side,int other,int slot,bool spread,char*line){
 const struct Species*x=dex+a->n,*y=dex+b->n;
 int id=slot<0?0:a->move[slot];const struct Move*m=moves+id;


 if(teamMove(id)){extraEffect(id,side,other,line);return;}
 if(forecast(id)){
  if(setWeather(forecast(id)))snprintf(line,48,"%s!",m->name);
  else snprintf(line,48,"Weather unchanged.");
  return;
 }
 struct Move ball;
 if(id==311&&climate){
  ball=*m;ball.type=(int[]){1,11,12,6,16,16}[climate];ball.power=100;m=&ball;
 }
 if(id==156){
  if(a->hp==maxhp(*a)){snprintf(line,48,"Rest failed.");return;}
  *condition(side)=(struct Condition){ASLEEP,2};
  a->hp=maxhp(*a);snprintf(line,48,"%.12s rested.",x->name);return;
 }
 if(healingMove(id)){
  int healed=recoverHP(a,(maxhp(*a)+1)/2);
  snprintf(line,48,"%.12s +%d HP",m->name,healed);return;
 }
 int aa=ability(a),ba=aa==104?0:ability(b);
 if(side!=other&&!selfStatus(id)&&((aa==158&&m->cat==3&&hasType(b,18))||(ba==43&&isSound(id)))){
  snprintf(line,48,"No effect on %.12s",y->name);return;
 }
 int accuracy=accuracyFor(side,other,m->accuracy);
 if((ba==8&&climate==SAND)||(ba==81&&(climate==SNOW||climate==HAIL)))accuracy=accuracy*4/5;
 if((id==87||id==542)&&climate==SUN)accuracy=50;
 if(((id==87||id==542)&&climate==RAIN)||(id==59&&(climate==SNOW||climate==HAIL)))accuracy=100;
 if(aa==55&&m->cat==1)accuracy=accuracy*4/5;
 if(ba==147&&!m->power&&accuracy>50)accuracy=50;
 if(aa==14)accuracy=accuracy*13/10;
 if(id&&m->accuracy&&rand()%100>=accuracy){snprintf(line,48,"%s missed!",x->name);return;}
 if(id&&((ba==31&&m->type==14)||(ba==273&&m->type==11)||(ba==157&&m->type==13)||(ba==10&&m->type==14)||(ba==11&&m->type==12)||(ba==26&&m->type==5)||(ba==18&&m->type==11))){
  if(ba==18)fireCharge[other]=true;
  if(ba==31)changes[other][SPA]=bounded(changes[other][SPA]+1);
  if(ba==157)changes[other][ATT]=bounded(changes[other][ATT]+1);
  if(ba==273)changes[other][DEF]=bounded(changes[other][DEF]+2);
  if(ba==10||ba==11)recoverHP(b,atLeastOne(maxhp(*b)/4));
  snprintf(line,48,"%s!",abilityName(ba));return;
 }
 if(extraMove(id)){extraEffect(id,side,other,line);return;}
 if(directCondition(id)){
  if(inflict(b,other,directCondition(id),id)){
   int kind=condition(other)->kind;
   if(ba==28&&(kind==BURNED||kind==PARALYZED||kind==POISONED||kind==TOXIC_POISON))inflict(a,side,kind,0);
   snprintf(line,48,"%.12s: %s",y->name,conditionName(other));
  }else snprintf(line,48,"No effect on %.12s",y->name);
  return;
 }
 if((id==138&&condition(other)->kind!=ASLEEP)||(id==173&&condition(side)->kind!=ASLEEP)){
  snprintf(line,48,"%.12s failed.",m->name);return;
 }
 if(id&&!m->power){
  for(int j=0;j<NUMSTATS;j++)if(id!=504&&effects[id].amount[j]<0&&protectedStat(ba,j)){
   snprintf(line,48,"%s!",abilityName(ba));return;
  }
  if(!changeStats(side,other,id)){snprintf(line,48,"No further change.");return;}
  if(ability(a)==86&&selfStatus(id))changeStats(side,other,id);
  if(ba==86&&!selfStatus(id))changeStats(side,other,id);
  if(ba==128&&side!=other&&!selfStatus(id))changes[other][ATT]=bounded(changes[other][ATT]+2);
  snprintf(line,48,"%s: %.12s",(paired?side>=2:side)?"Foe":"You",m->name);return;
 }
 int atk=battleStat(m->cat==2?x->spa:x->atk,a->level),def=battleStat(m->cat==2?y->spdef:y->def,b->level);
 atk=staged(atk,changes[side][m->cat==2?SPA:ATT]);
 def=staged(def,changes[other][m->cat==2?SPD:DEF]);
 int power=id?variablePower(id,m->power,a,b,side,other):50;
 int ailment=condition(other)->kind;
 if((id==506&&ailment)||(id==474&&(ailment==POISONED||ailment==TOXIC_POISON))||
    (id==263&&condition(side)->kind))power*=2;
 if(id)power=abilityPower(aa,m->type,power,a->hp*3<=maxhp(*a),makesContact[id]);
 if(aa==18&&fireCharge[side]&&m->type==11)power=power*3/2;
 if(aa==120&&recklessMove(id))power=power*6/5;
 if(aa==173&&jawMove(id))power=power*3/2;
 if(paired&&m->cat==2&&unit(side^1)->hp){
  int partner=ability(unit(side^1));
  if(partner==217)power=power*13/10;
  if((aa==57||aa==58)&&(partner==57||partner==58))atk=atk*3/2;
 }
 if(m->cat==1){
  if(aa==55)atk=atk*3/2;
  if(aa==37||aa==74)atk*=2;
  if(aa==62&&condition(side)->kind)atk=atk*3/2;
  if(ba==63&&ailment)def=def*3/2;
 }
 if(climate==SAND&&hasType(b,6)&&m->cat==2)def=def*3/2;
 if(climate==SNOW&&hasType(b,16)&&m->cat==1)def=def*3/2;
 if(aa==159&&climate==SAND&&(m->type==5||m->type==6||m->type==9))power=power*13/10;
 if(ba==47&&(m->type==11||m->type==16))atk=atLeastOne(atk/2);
 if(paired&&boosted[side])power=power*3/2;
 int mult=typeFactor(m->type,y->t1)*(y->t1==y->t2?2:typeFactor(m->type,y->t2));
 if(aa==113&&(m->type==1||m->type==2)&&hasType(b,8))
  mult=2*typeFactor(m->type,y->t1==8?(y->t2==8?0:y->t2):y->t1);
 if(aa==199&&m->type==12)power*=2;
 if(!mult||(ba==25&&mult<=4)){snprintf(line,48,"No effect on %.12s",y->name);return;}
 if(id==280)for(int j=0;j<3;j++)teamTurns[teamIndex(other)][j]=0;
 int before=b->hp,count=hitCount(id),hits=0;
 for(int h=1;h<=count&&b->hp&&a->hp;h++){
  if(h>1&&(id==167||id==788)&&rand()%100>=accuracyFor(side,other,m->accuracy))break;
  int p=id==167?power*h:power;
  int dmg=((2*a->level/5+2)*p*atk/(def?def:1)/50+2)*(85+rand()%16)/100;
  if(id&&(m->type==x->t1||m->type==x->t2))dmg=aa==91?dmg*2:dmg*3/2;
  if((climate==SUN&&m->type==11)||(climate==RAIN&&m->type==12))dmg=dmg*3/2;
  if((climate==SUN&&m->type==12)||(climate==RAIN&&m->type==11))dmg/=2;
  dmg=screenDamage(other,m->cat,dmg);
  if(spread)dmg=dmg*3/4;
  if(condition(side)->kind==BURNED&&m->cat==1&&aa!=62&&id!=263)dmg/=2;
  if(ba==199&&m->type==11)dmg/=2;
  if(ba==218&&m->type==11)dmg*=2;
  if(ba==218&&makesContact[id])dmg/=2;
  if(aa==111&&mult<4)dmg*=2;
  if(ba==116&&mult>4)dmg=dmg*3/4;
  if(ba==136&&b->hp==maxhp(*b))dmg/=2;
  int loss=adjustedDamage(id,a,b,atLeastOne(dmg*mult/4));
  if(ba==5&&b->hp==maxhp(*b)&&loss>=b->hp)loss=b->hp-1;
  loseHP(b,loss);
  if(id&&makesContact[id])contactHit(a,side,ba);
  hits++;
 }
 int dealt=before-b->hp;
 if(a->hp)postDamage(a,id,dealt);
 if(dealt&&b->hp){
  if(ba==195&&m->type==12)changes[other][DEF]=bounded(changes[other][DEF]+2);
  if(ba==243&&(m->type==12||m->type==11))changes[other][SPEED]=bounded(changes[other][SPEED]+6);
  if(ba==270&&m->type==11)changes[other][ATT]=bounded(changes[other][ATT]+1);
  if(ba==155&&(m->type==7||m->type==8||m->type==18))changes[other][SPEED]=bounded(changes[other][SPEED]+1);
  if(aa==143&&makesContact[id]&&ba!=19&&rand()%10<3)inflict(b,other,POISONED,id);
  if(m->type==11&&condition(other)->kind==FROZEN)condition(other)->kind=0;
  else if(ba!=19)inflict(b,other,secondaryCondition(id),id);
 }
 if(count>1)snprintf(line,48,"%.12s x%d -%d",m->name,hits,dealt);
 else snprintf(line,48,"%s %.13s -%d",(paired?side>=2:side)?"Foe":"You",id?m->name:"Struggle",dealt);
}
static void strike(int side,int slot){
 Mon*a=side?&foe:&party.slot[0],*b=side?&party.slot[0]:&foe;
 const char*blocked=blockedMove(side,slot<0?0:a->move[slot]);
 if(blocked){snprintf(message[side],48,"%.11s %.12s",dex[a->n].name,blocked);return;}
 int id=slot<0?0:a->move[slot];
 if(id==TELEPORT_MOVE){battleTeleport(a,side,slot);return;}
 spendPP(a,slot,side,selfStatus(id)?0:1<<(!side));
 if(dampStops(id,side)){snprintf(message[side],48,"Damp stopped the blast!");return;}
 impact(a,b,side,!side,slot,false,message[side]);
 if(slot>=0&&(a->move[slot]==120||a->move[slot]==153))a->hp=0;
}
static void winFight(void){
 Mon*m=party.slot;int lv=m->level,exp=dex[foe.n].xp*foe.level/7+1;
 if(rival<0||enemyIndex==rivals[duels[rival].tid].count)party.wins++;
 if(rival>=0)exp=exp*3/2;
 int oldSpecies=m->n;
 if(lv==100)exp=0;
 if(gainExp(m,exp)){
  snprintf(message[0],48,"%.14s evolved!",dex[oldSpecies].name);
  snprintf(message[1],48,"%.14s Lv%d",dex[m->n].name,m->level);
  panel(RESULT);return;
 }
 snprintf(message[0],48,"%s fainted!",dex[foe.n].name);
 snprintf(message[1],48,"+%d EXP   %s%d",exp,lv<m->level?"Level up! ":"Lv ",m->level);
 panel(RESULT);
}
static int enemyChoice(void){
 int slot=firstMove(&foe);
 if(rival>=0&&slot>=0){
  const struct Species*x=dex+foe.n,*y=dex+party.slot[0].n;
  int best=-1;
  for(int i=0;i<4;i++)if(canStrike(&foe,i)){
   const struct Move*m=moves+foe.move[i];
   int mult=typeFactor(m->type,y->t1)*(y->t1==y->t2?2:typeFactor(m->type,y->t2));
   int score=m->power*mult*(m->accuracy?m->accuracy:100)/100;
   if(m->type==x->t1||m->type==x->t2)score=score*3/2;
   if(!m->power)score=rand()%90;
   if(score>best){best=score;slot=i;}
  }
 }else if(slot>=0){do{slot=rand()%4;}while(!canStrike(&foe,slot));}
 return slot;
}
static bool checkFaint(void){
 if(!party.slot[0].hp){
  for(int j=1;j<party.count;j++)if(party.slot[j].hp){
   swapCondition(0,j);Mon tmp=party.slot[j];party.slot[j]=party.slot[0];party.slot[0]=tmp;
   if(!foe.hp){winFight();return true;}
   clearStages(0);onEntry(0);announce("Partner fainted!",dex[party.slot[0].n].name);panel(COMMAND);return true;
  }
  lostChallenge();rival=-1;healTeam();announce("Your team fainted.",returnToCenter()?"Back at the Center.":"Back in Viridian City.");panel(RESULT);return true;
 }
 if(!foe.hp){winFight();return true;}
 return false;
}
static bool resolveStrike(int side,int slot){strike(side,slot);return phase==WALK||checkFaint();}
static void endSingle(void){
 residual(party.slot,0);residual(&foe,1);tickWeather();tickTeamTurns();checkFaint();
}
static bool opponent(void){
 if(resolveStrike(1,enemyChoice()))return true;
 endSingle();return phase==RESULT;
}
static void useMove(int i){
 Mon*m=party.slot;
 if(firstMove(m)<0)i=-1;
 else if(!canStrike(m,i)){announce("Move unavailable.","Choose another move.");return;}
 panel(COMMAND);
 int a=battleStat(dex[m->n].spd,m->level),b=battleStat(dex[foe.n].spd,foe.level);
 a=staged(a,changes[0][SPEED]);b=staged(b,changes[1][SPEED]);
 a=effectiveSpeed(0,a);b=effectiveSpeed(1,b);
 int j=enemyChoice();
 int playerPriority=i<0?0:priorityFor(m,m->move[i]);
 int foePriority=j<0?0:priorityFor(&foe,foe.move[j]);
 bool first=playerPriority!=foePriority?playerPriority>foePriority:a!=b?a>b:rand()%2;
 if(!resolveStrike(first?0:1,first?i:j)&&!resolveStrike(first?1:0,first?j:i))endSingle();
}
static void receiveCatch(Mon m){
 if(party.count<6){
  conditions[party.count]=(struct Condition){0};party.slot[party.count++]=m;announce("Caught!",dex[m.n].name);
 }else{
  restMon(&m);vault.box[vault.count++]=m;
  snprintf(message[0],48,"Caught %.14s!",dex[m.n].name);
  snprintf(message[1],48,"Sent to PC box %d",(vault.count-1)/30+1);
 }
 panel(RESULT);
}
static void catchWithStatus(Mon m,int target){
 int index=party.count;
 struct Condition status=*condition(target);
 receiveCatch(m);
 if(index<6)conditions[index]=status;
}
static void toss(void){
 if(rival>=0){announce("Trainer battle","Cannot catch this one.");return;}
 if(!party.balls||!roomForCatch()){announce("Cannot throw a ball.","Check party and supplies.");return;}
 party.balls--;
 int hp=maxhp(foe),chance=(3*hp-2*foe.hp)*dex[foe.n].rate/(3*hp);
 if(rand()%256<catchOdds(1,chance)){
  catchWithStatus(foe,1);
 }else{announce("It broke free!","");panel(COMMAND);opponent();}
}
static void switchTo(int i){
 if(i<0||i>=party.count||!party.slot[i].hp)return;
 bool battle=phase==SWITCH;
 if(i){
  if(battle)onLeave(party.slot,0);swapCondition(0,i);
  Mon t=party.slot[0];party.slot[0]=party.slot[i];party.slot[i]=t;
  clearStages(0);
 }
 panel(battle?COMMAND:WALK);
 if(battle&&i){onEntry(0);announce("Go!","");opponent();}
}
#include "pairs.h"
static void action(int i){
 if(paired&&phase!=RESULT){pairAction(i);return;}
 switch(phase){
 case CHOOSE:chooseStarter(i);break;
 case RESULT:
  paired=false;active=0;
  if(rival>=0){
   const struct Duel*d=duels+rival;
   if(enemyIndex<rivals[d->tid].count){sendNext();break;}
   int prize=0;
   const struct Rival*r=rosterFor(d->tid);
   for(int k=0;k<r->count;k++)prize+=r->team[k].level*20;
   bool replay=beaten(d->tid);
   if(!replay)credit(prize);
   victories[d->tid/8]|=1u<<(d->tid%8);
   refreshGates();
   talking=rival;page=d->after;endPage=d->end;rival=-1;
   if(replay&&d->tid<=320&&leaderLines[d->tid].end){page=-1;talking=-1;notifyUser("Rematch won!");}
  }
  pauseSteps=6;panel(WALK);break;
 case COMMAND:
  if(i==0)panel(ATTACK);
  if(i==1)panel(SUPPLY);
  if(i==2)panel(SWITCH);
  if(i==3&&rival>=0){announce("Trainer battle","Cannot run away.");break;}
  if(i==3){pauseSteps=6;panel(WALK);notifyUser("Got away safely");}
  break;
 case ATTACK:useMove(i);break;
 case SWITCH:case ROSTER:switchTo(i);break;
 case SUPPLY:
  if(!i)toss();
  else if(canTreat(i,0,0)&&giveMedicine(supplies[i],0,0)){
   announce(wares[i],"");panel(COMMAND);opponent();
  }else announce("Cannot use this item.","");
  break;
 default:break;
 }
}
