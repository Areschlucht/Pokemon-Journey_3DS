enum Desk {CLOSED,DEPOSIT,WITHDRAW,REPLACE,BUY,SELL};
static enum Desk desk;
static int row,pcPage,chosen;
static char feedback[40];
static bool atCenter(void){return centerIndex(current)!=0;}
static bool atShop(void){switch(current){
 case 260:case 266:case 278:case 286:case 292:case 316:case 332:case 340:case 376:case 381:case 398:case 410:case 420:return true;
 default:return false;
 }}
static const int prices[]={600,700,1500,2500,1200,2000};
static bool trading(void){return desk==BUY||desk==SELL;}
static int pagesUsed(void){return vault.count?(vault.count+5)/6:1;}
static int rowCount(void){
 if(trading())return 6;
 if(desk!=WITHDRAW)return party.count;
 int n=vault.count-pcPage*6;return n>6?6:n;
}
static bool stoneShop;
static void openDesk(enum Desk d){
 stoneShop=false;desk=d;row=0;feedback[0]=0;
 if(pcPage>=pagesUsed())pcPage=pagesUsed()-1;
}
static void deskBack(void){openDesk(desk==REPLACE?WITHDRAW:CLOSED);}
static void flipDesk(void){
 if(desk==REPLACE){deskBack();return;}
 openDesk(trading()?(desk==BUY?SELL:BUY):(desk==WITHDRAW?DEPOSIT:WITHDRAW));
}
static void transact(int i){
 if((unsigned)i>=rowCount())return;
 row=i;
 const char*msg;
 if(trading()){
  if(stoneShop){
   if(vault.money<2100)msg="Not enough money.";
   else if(ownedResource(stoneIds[i])>=999)msg="Bag limit reached.";
   else{vault.money-=2100;medicine[i+1]++;msg="Purchased one.";}
   snprintf(feedback,sizeof feedback,"%s",msg);return;
  }
  int*qty=stock(i);
  if(desk==BUY){
   if(vault.money<prices[i])msg="Not enough money.";
   else if(*qty>=999)msg="Bag limit reached.";
   else{vault.money-=prices[i];(*qty)++;msg="Purchased one.";}
  }else if(!*qty)msg="None in your bag.";
  else if(vault.money>9999999-prices[i]/2)msg="Wallet full.";
  else{credit(prices[i]/2);(*qty)--;msg="Sold one.";}
 }else if(desk==DEPOSIT){
  if(vault.count>=PC_SIZE)msg="PC is full.";
  else if(!deposit(i))msg="Keep one healthy partner.";
  else{pcPage=(vault.count-1)/6;msg="Deposited.";}
 }else if(desk==WITHDRAW&&party.count==6){
  chosen=pcPage*6+i;openDesk(REPLACE);return;
 }else{
  bool swap=desk==REPLACE;
  if(!withdraw(swap?chosen:pcPage*6+i,i))return;
  openDesk(WITHDRAW);msg=swap?"Swapped.":"Withdrew one.";
 }
 if(row>=rowCount())row=0;
 snprintf(feedback,sizeof feedback,"%s",msg);
}
static void turnPage(int change){
 if(desk!=WITHDRAW)return;
 int n=pagesUsed();pcPage=(pcPage+n+change)%n;row=0;feedback[0]=0;
}
static void deskView(void){
 Color*b=*menu;backdrop(b);
 char s[48];
 if(trading())snprintf(s,sizeof s,"%s $%d",stoneShop?"Stones":desk==BUY?"Buy":"Sell",vault.money);
 else if(desk==WITHDRAW)snprintf(s,sizeof s,"Box %d   %d/5   %d/%d",pcPage/5+1,pcPage%5+1,vault.count,PC_SIZE);
 else if(desk==REPLACE)snprintf(s,sizeof s,"Swap %.12s with",dex[vault.box[chosen].n].name);
 else snprintf(s,sizeof s,"Deposit     Party %d/6",party.count);
 ribbon(b,8,5,304,29);caption(b,16,11,s,1);if(desk==BUY)caption(b,204,11,stoneShop?"Y  Items":"Y  Stones",1);
 for(int i=0;i<rowCount();i++){
  int x=8+155*(i%2),y=39+43*(i/2);
  if(i==row)ribbon(b,x,y,149,40);else atlasBox(b,x,y,149,40,cream);
  Mon*m=desk==WITHDRAW?vault.box+pcPage*6+i:party.slot+i;
  label(b,x+7,y+3,stoneShop?stoneNames[i]:trading()?wares[i]:dex[m->n].name,i==row?paper:ink);
  if(stoneShop)snprintf(s,sizeof s,"$2100  Bag %d",ownedResource(stoneIds[i]));else if(trading())snprintf(s,sizeof s,"$%d  Bag %d",prices[i]/(desk==BUY?1:2),*stock(i));
  else snprintf(s,sizeof s,"Lv%d %d/%d",m->level,m->hp,maxhp(*m));
  label(b,x+7,y+20,s,i==row?paper:pine);
 }
 const char*hint=trading()?"A trades one item":desk==WITHDRAW?(vault.count?"A withdraws   L/R pages":"No Pokemon stored."):desk==REPLACE?"Choose a party member.":"A deposits   X opens boxes";
 label(b,13,171,feedback[0]?feedback:hint,paper);
 if(desk==WITHDRAW){
  ribbon(b,8,194,44,40);caption(b,25,206,"<",1);
  ribbon(b,56,194,44,40);caption(b,73,206,">",1);
 }
 int x=desk==WITHDRAW?104:8;
 if(desk!=REPLACE){
  ribbon(b,x,194,210-x,40);
  caption(b,x+10,206,trading()?(desk==BUY?"X  Sell":"X  Buy"):(desk==DEPOSIT?"X  Withdraw":"X Deposit"),1);
 }
 ribbon(b,215,194,97,40);caption(b,233,206,"B Back",1);
}
#ifdef __3DS__
static void deskInput(unsigned down){
 if(desk==BUY&&(down&KEY_Y)){stoneShop=!stoneShop;row=0;feedback[0]=0;return;}
 if(down&KEY_TOUCH){
  touchPosition t;hidTouchRead(&t);
  int x=t.px,y=t.py;
  if(desk==BUY&&x>=195&&x<312&&y>=5&&y<34){stoneShop=!stoneShop;row=0;feedback[0]=0;return;}
  if(y>=39&&y<165&&x>=8&&x<312&&(x-8)%155<149&&(y-39)%43<40)
   transact((y-39)/43*2+(x-8)/155);
  if(y>=194&&y<234&&x>=8&&x<312){
   if(x>=215)deskBack();
   else if(desk==WITHDRAW&&x<100)turnPage(x<54?-1:1);
   else if(x<210&&desk!=REPLACE)flipDesk();
  }
  return;
 }
 int n=rowCount();
 if(down&KEY_B)deskBack();
 else if(down&KEY_X)flipDesk();
 else if(down&KEY_L)turnPage(-1);
 else if(down&KEY_R)turnPage(1);
 else if(down&KEY_A)transact(row);
 else if(n){
  int delta=down&KEY_DRIGHT?1:down&KEY_DLEFT?-1:down&KEY_DDOWN?(n==2?1:2):down&KEY_DUP?(n==2?-1:-2):0;
  row=(row+n*2+delta)%n;
 }
}
#endif
