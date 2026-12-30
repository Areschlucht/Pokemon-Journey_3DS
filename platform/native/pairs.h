// Slots 0 and 1 face 2 and 3. Commands refer to slots so switching
// redirects incoming attacks to the replacement.
enum OrderKind {MOVE,CHANGE,HEAL,THROW};
struct Order {int kind,slot,target,priority,speed,tie;};
static struct Order plans[4];
static char history[4][40];
static int lines;
static Mon enemies[2],guest;
static int guestId,guestIndex,selected;
static Mon*unit(int i){
 if(i>=2)return enemies+i-2;
 if(i==1&&format==2)return &guest;
 return party.slot+i;
}
static void recordAction(int i,const char*what){
 if(lines<4)snprintf(history[lines++],40,"%s %.12s  %.15s",i<2?"You":"Foe",dex[unit(i)->n].name,what);
}

static void swapParty(int i,int j){
 swapCondition(i,j);Mon tmp=party.slot[i];party.slot[i]=party.slot[j];party.slot[j]=tmp;
 clearStages(i);
}
static int partnerTrainer(void){
 for(unsigned i=0;i<sizeof duels/sizeof *duels;i++)
  if((rival<0||duels[i].tid!=duels[rival].tid)&&duels[i].tid&&!duels[i].pair&&beaten(duels[i].tid))return duels[i].tid;
 return rival>=0&&duels[rival].tid==14?15:14;
}
static void guestNext(void){
 struct Member g=rivals[guestId].team[guestIndex++];
 g.level=party.slot[0].level;
 *condition(1)=(struct Condition){0};guest=createMon(g.n,g.level);clearStages(1);
}
static void beginPair(int i,Mon left,Mon right){
 resetTeamTurns();resetOpponents();lines=0;paired=true;rival=i;enemyIndex=2;active=0;
 enemies[0]=left;enemies[1]=right;
 for(int k=0;k<4;k++)clearStages(k);
 if(format==2){
  guestId=partnerTrainer();guestIndex=0;guestNext();
 }else if(!party.slot[1].hp){
  for(int j=2;j<party.count;j++)if(party.slot[j].hp){swapParty(1,j);break;}
 }
 for(int k=0;k<4;k++)onEntry(k);
 announce(i<0?"Two wild opponents!":rivals[duels[i].tid].name,"Choose your first action.");
 if(format==2)snprintf(message[1],48,"Partner: %.14s",rivals[guestId].name);
 panel(COMMAND);
}
enum Scope {ONE,SELF,BOTH,FIELD};
static int scope(int id){
 if(id==TELEPORT_MOVE||teamMove(id)||forecast(id)||id==156||support(id)||healingMove(id))return SELF;
 if(moves[id].target==5)return FIELD;
 if(stageMove(id)){
  for(int j=0;j<NUMSTATS;j++)if(effects[id].amount[j]>0)return SELF;
 }
 return moves[id].target==3?BOTH:ONE;
}
static int liveOpponent(int i){
 int a=i<2?2:0;
 if(!unit(a)->hp)return a+1;
 if(!unit(a+1)->hp)return a;
 return a+rand()%2;
}
static int maskFor(int i,int id,int target){
 int group=scope(id);
 if(group==SELF)return 1<<i;
 if(group==ONE){
  if(!unit(target)->hp){
   if((target<2)==(i<2))return 0;
   target^=1;
  }
  return unit(target)->hp?1<<target:0;
 }
 int mask=0;
 for(int j=0;j<4;j++)if(j!=i&&unit(j)->hp&&(group==FIELD||(i<2)!=(j<2)))mask|=1<<j;
 return mask;
}
static bool guarded[4],wide[2],quick[2];
static int redirect[2]={-1,-1};
static void executeMove(int i,struct Order order){
 Mon*m=unit(i);
 int slot=order.slot,id=slot<0?0:m->move[slot];
 if(id==TELEPORT_MOVE){battleTeleport(m,i,slot);return;}
 if(forecast(id)){m->pp[slot]--;impact(m,m,i,i,slot,false,message[i/2]);return;}
 if(support(id)){
  m->pp[slot]--;
  if(id==182||id==197)guarded[i]=true;
  if(id==469)wide[i/2]=true;
  if(id==501)quick[i/2]=true;
  if(id==270)boosted[i^1]=true;
  if(id==266||id==476)redirect[i/2]=i;
  snprintf(message[i/2],48,"%.10s %.13s",dex[m->n].name,moves[id].name);
  return;
 }
 int target=order.target;
 int redirector=redirect[target/2];
 if(scope(id)==ONE){
  if(target/2!=i/2&&redirector>=0&&unit(redirector)->hp)target=redirector;
  else target=lightningTarget(i,target,id);
 }
 int targets=maskFor(i,id,target);
 if(!targets)return;
 spendPP(m,slot,i,targets);
 if(dampStops(id,i)){snprintf(message[i/2],48,"Damp stopped the blast!");return;}
 char line[48]={0};
 int damage=0;
 for(int j=0;j<4;j++)if(targets&(1<<j)){
  if(j!=i&&(guarded[j]||(wide[j/2]&&scope(id)>=BOTH)||
    (quick[j/2]&&priorityFor(m,id)>0&&i/2!=j/2)))continue;
  int hp=unit(j)->hp;
  impact(m,unit(j),i,j,slot,(targets&(targets-1))!=0,line);
  damage+=hp-unit(j)->hp;
 }
 if(id==120||id==153)m->hp=0;
 if(id&&moves[id].power)snprintf(message[i/2],48,"%.9s %.10s -%d",dex[m->n].name,moves[id].name,damage);
 else snprintf(message[i/2],48,"%.26s",line);
}
static struct Order cpuOrder(int i){
 Mon*m=unit(i);int target=liveOpponent(i);
 int best=-1,slot=-1;
 for(int j=0;j<4;j++)if(canStrike(m,j)){
  int id=m->move[j];
  const struct Move*mv=moves+id;
  int score=mv->power?0:rand()%80;
  int mask=maskFor(i,id,target);
  for(int k=0;k<4;k++)if(mask&(1<<k)){
   const struct Species*y=dex+unit(k)->n;
   int mult=typeFactor(mv->type,y->t1)*(y->t1==y->t2?2:typeFactor(mv->type,y->t2));
   score+=mv->power*mult*((i<2)==(k<2)?-1:1);
  }
  if(score>best||slot<0){slot=j;best=score;}
 }
 return (struct Order){MOVE,slot,target};
}
static bool faster(int a,int b){
 struct Order x=plans[a],y=plans[b];
 if(x.priority!=y.priority)return x.priority>y.priority;
 if(x.speed!=y.speed)return x.speed>y.speed;
 return x.tie>y.tie;
}
static void finishRound(void){
 int count=format==2?1:2;
 for(int j=0;j<2;j++)if(!enemies[j].hp&&enemies[j].n){
  int exp=dex[enemies[j].n].xp*enemies[j].level/7+1;
  if(rival>=0)exp=exp*3/2;
  int alive=!!unit(0)->hp+(count==2&&unit(1)->hp);
  for(int i=0;i<count;i++)if(unit(i)->hp)gainExp(unit(i),exp/alive);
  enemies[j]=(Mon){0};
  if(rival>=0){
   const struct Rival*r=rosterFor(duels[rival].tid);
   if(enemyIndex<r->count){enemies[j]=member(r->team[enemyIndex++]);clearStages(j+2);*condition(j+2)=(struct Condition){0};onEntry(j+2);}
  }
 }
 for(int i=0;i<count;i++)if(!unit(i)->hp){
  for(int j=count;j<party.count;j++)if(party.slot[j].hp){swapParty(i,j);onEntry(i);break;}
 }
 if(!unit(0)->hp&&count==2&&unit(1)->hp){
  int tmp[NUMSTATS];memcpy(tmp,changes[1],sizeof tmp);
  swapParty(0,1);fireCharge[0]=fireCharge[1];fireCharge[1]=false;memcpy(changes[0],tmp,sizeof tmp);clearStages(1);
 }
 if(!unit(0)->hp){
  lostChallenge();rival=-1;healTeam();announce("Your team fainted.",returnToCenter()?"Back at the Center.":"Back in Viridian City.");panel(RESULT);return;
 }
 if(!enemies[0].hp&&!enemies[1].hp){
  party.wins++;announce("Battle won!","Experience awarded.");panel(RESULT);return;
 }
 if(format==2&&!guest.hp&&guestIndex<rivals[guestId].count){guestNext();onEntry(1);}
 active=0;panel(COMMAND);
}
static void resolveRound(void){
 for(int i=0;i<4;i++)guarded[i]=boosted[i]=false;
 for(int i=0;i<2;i++){wide[i]=quick[i]=false;redirect[i]=-1;}
 lines=0;int order[4],n=0;
 announce("","");
 for(int i=0;i<4;i++)if(unit(i)->hp){
  if(i>=2||(i==1&&format==2))plans[i]=cpuOrder(i);
  struct Order*o=plans+i;
  int id=o->kind==MOVE&&o->slot>=0?unit(i)->move[o->slot]:0;
  o->priority=o->kind==CHANGE?7:o->kind!=MOVE?6:priorityFor(unit(i),id);
  o->speed=staged(battleStat(dex[unit(i)->n].spd,unit(i)->level),changes[i][SPEED]);
  o->speed=effectiveSpeed(i,o->speed);o->tie=rand();
  int j=n++;while(j&&faster(i,order[j-1])){order[j]=order[j-1];j--;}order[j]=i;
 }
 for(int j=0;j<n;j++){
  int i=order[j];Mon*m=unit(i);if(!m->hp)continue;
  struct Order o=plans[i];
  if(o.kind==CHANGE){onLeave(m,i);swapParty(i,o.slot);onEntry(i);recordAction(i,"Switched in");}
  else if(o.kind==HEAL){
   if(giveMedicine(supplies[o.slot],i,0))recordAction(i,wares[o.slot]);
  }else if(o.kind==THROW){
   Mon w=*unit(o.target);int hp=maxhp(w);
   recordAction(i,"Poke Ball");party.balls--;
   if(rand()%256<catchOdds(o.target,(3*hp-2*w.hp)*dex[w.n].rate/(3*hp))){
    catchWithStatus(w,o.target);return;
   }
   announce("It broke free!","");
  }else{
   if(!unit(i<2?2:0)->hp&&!unit(i<2?3:1)->hp)break;
   const char*blocked=blockedMove(i,o.slot<0?0:m->move[o.slot]);
   if(blocked){recordAction(i,blocked);continue;}
   recordAction(i,o.slot<0?"Struggle":moves[m->move[o.slot]].name);
   executeMove(i,o);
   if(!paired)return;
  }
 }
 if(unit(2)->hp||unit(3)->hp)for(int k=0;k<4;k++)residual(unit(k),k);
 tickWeather();tickTeamTurns();
 finishRound();
}
static void queueOrder(int kind,int slot,int target){
 plans[active]=(struct Order){kind,slot,target};
 if(!active&&format!=2&&unit(1)->hp&&kind!=THROW){
  active=1;panel(COMMAND);announce("Second action","Choose a command.");return;
 }
 resolveRound();
}
static void pairAction(int i){
 Mon*m=unit(active);
 switch(phase){
 case COMMAND:
  if(i==0)panel(ATTACK);
  if(i==1)panel(SUPPLY);
  if(i==2)panel(SWITCH);
  if(i==3){
   if(rival>=0)announce("Trainer battle","Cannot run away.");
   else{paired=false;active=0;pauseSteps=6;panel(WALK);}
  }
  break;
 case ATTACK:
  if(firstMove(m)<0)i=-1;
  else if(!canStrike(m,i)){announce("Move unavailable.","Choose another move.");return;}
  selected=i;
  if(scope(i<0?0:m->move[i])==ONE){panel(TARGET);cursor=!unit(2)->hp;}
  else queueOrder(MOVE,i,liveOpponent(active));
  break;
 case TARGET:{
  int target=i==2?active^1:i+2;
  if(target<4&&unit(target)->hp)queueOrder(MOVE,selected,target);
  break;}
 case SWITCH:
  if(i<(format==2?1:2)||!party.slot[i].hp||(active&&plans[0].kind==CHANGE&&plans[0].slot==i))
   announce("Cannot switch there.","Choose a reserve.");
  else queueOrder(CHANGE,i,0);
  break;
 case SUPPLY:
  if(!i){
   if(rival>=0||!party.balls||!roomForCatch())announce("Cannot throw a ball.","Check battle and bag.");
   else if(enemies[0].hp&&enemies[1].hp)announce("Two wild opponents!","Defeat one before catching.");
   else if(active)announce("Select Bag first.","Undo the first action.");
   else queueOrder(THROW,0,liveOpponent(0));
  }else if(!canTreat(i,active,active&&plans[0].kind==HEAL&&plans[0].slot==i))
   announce("Cannot use this item.","");
  else queueOrder(HEAL,i,0);
  break;
 default:break;
 }
}
