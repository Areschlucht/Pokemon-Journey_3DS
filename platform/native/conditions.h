static struct Condition*condition(int i){
 if(!paired)return conditions+(i?6:0);
 if(i>=2)return conditions+6+i-2;
 if(i==1&&format==2)return conditions+8;
 return conditions+i;
}
static void swapCondition(int a,int b){
 swapLessons(a,b);
 struct Condition c=conditions[a];conditions[a]=conditions[b];conditions[b]=c;
 if(conditions[b].kind==TOXIC_POISON)conditions[b].turns=0;
}
static void clearConditions(void){memset(conditions,0,sizeof conditions);}
static bool hasType(Mon*m,int t){return dex[m->n].t1==t||dex[m->n].t2==t;}
static int directCondition(int id){
 switch(id){
 case 47:case 79:case 95:case 147:return ASLEEP;
 case 78:case 86:case 137:return PARALYZED;
 case 261:return BURNED;
 case 77:case 139:return POISONED;
 case 92:return TOXIC_POISON;
 default:return 0;
 }
}
static int secondaryCondition(int id){
 int chance=10,effect=0;
 switch(id){
 case 40:case 188:case 398:chance=30;effect=POISONED;break;
 case 305:chance=50;effect=TOXIC_POISON;break;
 case 52:case 53:case 7:case 126:case 257:case 394:case 424:case 708:effect=BURNED;break;
 case 436:chance=30;effect=BURNED;break;
 case 517:return BURNED;
 case 58:case 59:case 8:case 423:case 573:effect=FROZEN;break;
 case 84:case 85:case 9:case 422:effect=PARALYZED;break;
 case 34:case 87:case 209:case 225:case 395:case 435:chance=30;effect=PARALYZED;break;
 case 192:case 609:return PARALYZED;
 default:return 0;
 }
 return rand()%100<chance?effect:0;
}
static bool inflict(Mon*m,int i,int kind,int id){
 struct Condition*c=condition(i);
 if(!kind||!m->hp||c->kind)return false;
 int ab=primaryAbility[m->n];
 if((kind==ASLEEP&&(ab==15||ab==72||ab==175))||(kind==BURNED&&(ab==41||ab==199||ab==270))||(kind==FROZEN&&ab==40)||
    (kind==PARALYZED&&ab==7)||((kind==POISONED||kind==TOXIC_POISON)&&ab==17))return false;
 if(ab==142&&(id==77||id==78||id==79||id==147))return false;
 if(((id==77||id==78||id==79||id==147)&&hasType(m,13))||
    ((kind==POISONED||kind==TOXIC_POISON)&&(hasType(m,4)||hasType(m,9)))||
    (kind==BURNED&&hasType(m,11))||(kind==FROZEN&&hasType(m,16))||
    (kind==PARALYZED&&(hasType(m,14)||(id==86&&hasType(m,5)))))return false;
 c->kind=kind;c->turns=kind==ASLEEP?1+rand()%3:0;return true;
}
static int combatSpeed(int i,int speed){
 int a=primaryAbility[battler(i)->n];
 if((a==33&&climate==RAIN)||(a==34&&climate==SUN)||(a==146&&climate==SAND)||(a==202&&(climate==HAIL||climate==SNOW)))speed*=2;
 return condition(i)->kind==PARALYZED?speed/2:speed;
}
static int catchOdds(int i,int chance){
 switch(condition(i)->kind){
 case CLEAR_HP:return chance;
 case ASLEEP:case FROZEN:return chance*5/2;
 default:return chance*3/2;
 }
}
static const char*blockedMove(int i,int id){
 struct Condition*c=condition(i);
 if(c->kind==ASLEEP){
  if(c->turns){c->turns--;if(primaryAbility[battler(i)->n]==48&&c->turns)c->turns--;return id==173?NULL:"Fast asleep";}
  c->kind=0;
 }
 if(c->kind==FROZEN){
  if(id!=172&&id!=394&&rand()%5)return "Frozen solid";
  c->kind=0;
 }
 if(c->kind==PARALYZED&&rand()%4==0)return "Paralyzed";
 return NULL;
}
static void residual(Mon*m,int i){
 struct Condition*c=condition(i);int loss=0;
 if(!m->hp)return;
 int ab=primaryAbility[m->n];
 bool sand=climate==SAND&&!hasType(m,5)&&!hasType(m,6)&&!hasType(m,9)&&ab!=8&&ab!=146&&ab!=159;
 bool hail=climate==HAIL&&!hasType(m,16)&&ab!=81&&ab!=115;
 if((sand||hail)&&ab!=98&&ab!=142){int n=maxhp(*m)/16;if(n<1)n=1;m->hp=m->hp>n?m->hp-n:0;if(!m->hp)return;}
 if((ab==44&&climate==RAIN)||(ab==115&&(climate==SNOW||climate==HAIL))){int n=maxhp(*m)/16;m->hp+=n?n:1;if(m->hp>maxhp(*m))m->hp=maxhp(*m);}
 if(ab==93&&climate==RAIN)*c=(struct Condition){0};
 if(primaryAbility[m->n]==3)changes[i][SPEED]=bounded(changes[i][SPEED]+1);
 if(primaryAbility[m->n]==61&&c->kind&&rand()%3==0)*c=(struct Condition){0};
 if(c->kind==BURNED)loss=maxhp(*m)/16;
 else if(c->kind==POISONED)loss=maxhp(*m)/8;
 else if(c->kind==TOXIC_POISON){
  if(c->turns<15)c->turns++;
  loss=maxhp(*m)*c->turns/16;
 }else return;
 if(loss<1)loss=1;
 m->hp=m->hp>loss?m->hp-loss:0;
}
static const char*conditionName(int i){
 return ailmentLabel(condition(i)->kind);
}
