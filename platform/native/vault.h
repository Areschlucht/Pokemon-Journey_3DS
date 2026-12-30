#define PC_SIZE 420
#define START_FUNDS 3000
struct Vault {int money,count;Mon box[PC_SIZE];};
static struct Vault vault={.money=START_FUNDS};
static bool validVault(const struct Vault*v){
 if((unsigned)v->count>PC_SIZE||(unsigned)v->money>9999999)return false;
 struct Team one={.count=1};
 for(int i=0;i<v->count;i++){
  one.slot[0]=v->box[i];
  if(!goodTeam(&one))return false;
 }
 return true;
}
static bool roomForCatch(void){return party.count<6||vault.count<PC_SIZE;}
static void credit(int amount){
 vault.money+=amount;
 if(vault.money>9999999)vault.money=9999999;
}
static void restMon(Mon*m){
 m->hp=maxhp(*m);
 for(int j=0;j<4;j++)m->pp[j]=moves[m->move[j]].pp;
}
static bool deposit(int i){
 if((unsigned)i>=party.count||vault.count==PC_SIZE)return false;
 int healthy=-1;
 for(int k=0;k<party.count;k++)if(k!=i&&party.slot[k].hp){healthy=k;break;}
 if(healthy<0)return false;
 Mon m=party.slot[i];restMon(&m);
 vault.box[vault.count++]=m;
 party.count--;
 memmove(conditions+i,conditions+i+1,(party.count-i)*sizeof *conditions);
 conditions[party.count]=(struct Condition){0};
 memmove(party.slot+i,party.slot+i+1,(party.count-i)*sizeof m);
 party.slot[party.count]=(Mon){0};
 if(!party.slot[0].hp){
  struct Condition c=conditions[0];conditions[0]=conditions[healthy-1];conditions[healthy-1]=c;
  Mon tmp=party.slot[0];party.slot[0]=party.slot[healthy-1];party.slot[healthy-1]=tmp;
 }
 return true;
}
static bool withdraw(int i,int replace){
 if((unsigned)i>=vault.count)return false;
 Mon m=vault.box[i];restMon(&m);
 if(party.count==6){
  if((unsigned)replace>=6)return false;
  conditions[replace]=(struct Condition){0};vault.box[i]=party.slot[replace];restMon(&vault.box[i]);party.slot[replace]=m;
 }else{
  conditions[party.count]=(struct Condition){0};party.slot[party.count++]=m;
  vault.count--;
  memmove(vault.box+i,vault.box+i+1,(vault.count-i)*sizeof m);
  vault.box[vault.count]=(Mon){0};
 }
 return true;
}
