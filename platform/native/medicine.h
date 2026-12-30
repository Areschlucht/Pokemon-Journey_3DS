static bool usable(int id){return (id>=28&&id<=34)||(id>=43&&id<=52);}
// Preview and use share the same effect rules. Previews only modify local copies.
static bool applyMedicine(int id,Mon*m,struct Condition*c,int move){
 if(!usable(id))return false;
 int max=maxhp(*m),hp=m->hp;
 if(id==33||id==34){
  if(hp)return false;
  m->hp=id==33?max/2:max;
  *c=(struct Condition){0};
 }else if(!hp)return false;
 else if(id<=32){
  if(hp==max&&(id!=32||!c->kind))return false;
  int gain=id==28?20:id==29?60:id==30?120:max;
  m->hp=hp+gain>max?max:hp+gain;
  if(id==32)*c=(struct Condition){0};
 }else if(id<=48){
  const int kinds[]={POISONED,PARALYZED,BURNED,FROZEN,ASLEEP,CLEAR_HP};
  if(!c->kind||(id!=48&&c->kind!=kinds[id-43]&&!(id==43&&c->kind==TOXIC_POISON)))return false;
  *c=(struct Condition){0};
 }else{
  bool changed=false;
  for(int j=0;j<4;j++){
   if(!m->move[j]||(id<51&&move!=j))continue;
   int pp=moves[m->move[j]].pp;
   if(m->pp[j]>=pp)continue;
   changed=true;
   m->pp[j]=id%2&&m->pp[j]+10<pp?m->pp[j]+10:pp;
  }
  if(!changed)return false;
 }
 return true;
}
static bool giveMedicine(int id,int slot,int move){
 if(!usable(id)||(unsigned)slot>=party.count)return false;
 int *qty=id==28?&party.potions:&medicine[id];
 if(*qty<=0||!applyMedicine(id,party.slot+slot,conditions+slot,move))return false;
 --*qty;return true;
}
static int ppMissing(const Mon*m){
 int total=0;
 for(int j=0;j<4;j++)if(m->move[j])total+=moves[m->move[j]].pp-m->pp[j];
 return total;
}
static bool acceptsItem(int id,int slot,int move){
 if((unsigned)slot>=party.count)return false;
 Mon m=party.slot[slot];
 struct Condition c=conditions[slot];
 if((id==49||id==50)&&move<0)return m.hp>0&&ppMissing(&m)>0;
 return applyMedicine(id,&m,&c,move);

}
static int bagRow,selectedItem,recipient=-1;
static const char*bagHint;
static int itemRow;
static const char*itemLabel;
static char usedText[36];
static bool acceptsRow(int row){
 if(resource(selectedItem))return (unsigned)row<party.count&&eligible(selectedItem,party.slot+row);
 return !selectedItem||acceptsItem(selectedItem,recipient<0?row:recipient,recipient<0?-1:row);
}
static int firstTarget(int rows){
 for(int j=0;j<rows;j++)if(acceptsRow(j))return j;
 return 0;
}
static void openBag(void){
 bag=true;bagRow=bagPage=selectedItem=0;recipient=-1;bagHint=NULL;
}
static void bagBack(void){
 if(recipient>=0){bagRow=recipient;recipient=-1;}
 else if(selectedItem){selectedItem=0;bagRow=itemRow;}
 else bag=false;
 bagHint=NULL;
}
static int bagCount(int count){
 if(recipient>=0){int n=0;while(n<4&&party.slot[recipient].move[n])n++;return n;}
 if(selectedItem)return party.count;
 int n=count-bagPage*6;return n>6?6:n;
}
static void chooseItem(int row){
 int which[ITEMS],qty[ITEMS],count=bagItems(which,qty);
 if(row<0||row>=bagCount(count))return;
 bagHint=NULL;bagRow=row;
 if(!selectedItem){
  int item=which[bagPage*6+row],id=loot[item].id;
  if(id==120){if(useRope())bag=false;else bagHint="Cannot escape here";return;}
  if(!usable(id)&&!resource(id)){bagHint="Cannot use here";return;}
  selectedItem=id;itemRow=row;itemLabel=loot[item].name;
  bagRow=firstTarget(party.count);
  if(!acceptsRow(bagRow))bagHint="No eligible party members";
  return;
 }
 if(!acceptsRow(row)){bagHint=recipient>=0?"PP already full":"No effect on this partner";return;}
 if(resource(selectedItem)){
  if(evolveItem(selectedItem,row)){Mon*m=party.slot+row;snprintf(usedText,sizeof usedText,"%.14s Lv%d",dex[m->n].name,m->level);notifyUser(usedText);selectedItem=0;bag=false;}
  return;
 }
 if(recipient<0&&(selectedItem==49||selectedItem==50)){
  recipient=row;bagRow=firstTarget(bagCount(count));return;
 }
 int slot=recipient<0?row:recipient;
 Mon before=party.slot[slot];
 if(!giveMedicine(selectedItem,slot,row)){bagHint="No effect";return;}
 int hp=party.slot[slot].hp-before.hp;
 int pp=ppMissing(&before)-ppMissing(party.slot+slot);
 const char*name=dex[before.n].name;
 if(pp>0)snprintf(usedText,sizeof usedText,"%.12s  +%d PP",name,pp);
 else if(!before.hp)snprintf(usedText,sizeof usedText,"%.12s revived",name);
 else if(hp>0)snprintf(usedText,sizeof usedText,"%.12s  +%d HP",name,hp);
 else snprintf(usedText,sizeof usedText,"%.12s cured",name);
 selectedItem=0;recipient=-1;bagHint=usedText;
 count=bagItems(which,qty);
 if(bagPage*6>=count&&bagPage>0)bagPage--;
 bagRow=itemRow<bagCount(count)?itemRow:0;
}
#ifdef __3DS__
static void bagInput(unsigned down){
 int which[ITEMS],qty[ITEMS],count=bagItems(which,qty);
 if(down&KEY_TOUCH){
  touchPosition t;hidTouchRead(&t);
  if(t.py>=194&&t.py<234){
   if(t.px>=100&&t.px<220)down|=KEY_B;
   else if(!selectedItem&&t.px>=8&&t.px<96)down|=KEY_LEFT;
   else if(!selectedItem&&t.px>=224&&t.px<312)down|=KEY_RIGHT;
  }
  else if(t.px>=18&&t.px<300&&t.py>=41&&t.py<179){chooseItem((t.py-41)/23);return;}
 }
 if(down&(KEY_B|KEY_R)){bagBack();return;}
 if(!selectedItem&&(down&(KEY_LEFT|KEY_RIGHT))){
  int n=count?(count+5)/6:1;
  bagPage=(bagPage+n+((down&KEY_LEFT)?-1:1))%n;bagRow=0;bagHint=NULL;
 }
 int rows=bagCount(count);
 if(rows&&(down&(KEY_UP|KEY_DOWN))){
  bagHint=NULL;
  int dir=(down&KEY_UP)?-1:1,old=bagRow;
  do{bagRow=(bagRow+rows+dir)%rows;}while(bagRow!=old&&!acceptsRow(bagRow));
 }
 if(down&KEY_A)chooseItem(bagRow);
}
#endif
// The same slots are used on the counter and in the battle bag.
static const int supplies[]={1,28,29,30,48,32};
static const char*wares[]={"Poke Ball","Potion","Super Potion","Hyper Potion","Full Heal","Full Restore"};
static int*stock(int i){
 return i==0?&party.balls:i==1?&party.potions:&medicine[supplies[i]];
}
static bool canTreat(int i,int slot,int reserved){
 if(i<1||i>=6||slot<0||slot>=party.count||*stock(i)<=reserved)return false;
 Mon m=party.slot[slot];
 return m.hp&&((i!=4&&m.hp<maxhp(m))||(i>=4&&conditions[slot].kind));
}
