static Color fight[160][512];
static void monster(int n,int back,int x,int y){
 static unsigned char raw[4][4128];
 static int last[4];
 int cache=back*2+(x>=120);
 if(n<1||n>=1550||!dex[n].hp)return;
 if(last[cache]!=n){
  FILE*f=fopen(DATA "dex.bin","rb");if(!f)return;
  bool ok=!fseek(f,dex[n].offset,SEEK_SET)&&fread(raw[cache],1,4128,f)==4128;fclose(f);
  if(!ok)return;
  last[cache]=n;
 }
 int size=paired?40:64;
 for(int v=0;v<size;v++)for(int u=0;u<size;u++){
  int j=(v*64+32)/size,i=(u*64+32)/size;
  int k=(j/8*8+i/8)*32+(j%8)*4+i%8/2;
  int p=raw[cache][32+2048*back+k]>>(4*(i&1))&15;
  if(p)memcpy(&fight[y+v][x+u],raw[cache]+2*p,2);
 }
}
static void health(Mon m,int x,int y){
 char s[44];snprintf(s,sizeof s,"%s Lv%d",dex[m.n].name,m.level);
 label(*fight,x,y,s,ink);rect(*fight,x,y+17,98,6,ink);
 rect(*fight,x+1,y+18,96*m.hp/maxhp(m),4,m.hp*4<=maxhp(m)?red:0x354a);
 snprintf(s,sizeof s,"%d/%d HP",m.hp,maxhp(m));label(*fight,x,y+24,s,ink);
 if(phase!=CHOOSE&&phase!=ROSTER)label(*fight,x+76,y+24,conditionName(x==8),red);
}
static void pairScene(void){
 rect(*fight,0,58,240,102,0xde8f);
 for(int i=0;i<4;i++){
  Mon m=*unit(i);
  if(!m.hp)continue;
  int x=(i%2)*120,y=i<2?60:1;
  monster(m.n,i<2,x+40,y);
  rect(*fight,x,y+43,120,16,ink);
  char name[32];snprintf(name,32,"L%d",m.level);
  label(*fight,x+4,y+12,name,ink);
  label(*fight,x+4,y+25,conditionName(i),red);
  snprintf(name,32,"%.14s",dex[m.n].name);
  label(*fight,x+3,y+43,name,i==active?0xff60:paper);
  rect(*fight,x+3,y+40,114,4,ink);
  rect(*fight,x+4,y+41,112*m.hp/maxhp(m),2,m.hp*4<=maxhp(m)?red:0x354a);
 }
 rect(*fight,0,119,240,41,ink);
 for(int j=0;j<2;j++)label(*fight,8,122+17*j,message[j],paper);
}
static int choices(void){
 switch(phase){
 case TARGET:return unit(active^1)->hp?3:2;
 case CHOOSE:return STARTERS;
 case COMMAND:case ATTACK:return 4;
 case SUPPLY:return 6;
 case ROSTER:case SWITCH:return party.count;
 default:return 1;
 }
}
static bool usingPotion;
static void fieldPotion(int i){
 if(i<0||i>=party.count||!party.potions)return;
 Mon*m=party.slot+i;
 if(!m->hp||m->hp>=maxhp(*m))return;
 m->hp+=20;
 if(m->hp>maxhp(*m))m->hp=maxhp(*m);
 party.potions--;
 usingPotion=false;
}
#include "hallview.h"
#include "lessonview.h"
static void battleView(void){
 if(lessonCount){lessonView();return;}
 if(phase==ROSTER&&hallOpen&&hallCount()){showHall();return;}
 Color*b=*menu;backdrop(b);
 rect(*fight,0,0,240,160,0xd75c);
 char s[64],sub[64];int first=(cursor/6)*6;
 if(phase==CHOOSE||phase==ROSTER){
  Mon m=phase==CHOOSE?createMon(starters[cursor],5):party.slot[cursor];
  monster(m.n,0,12,22);health(m,85,30);
  snprintf(s,sizeof s,"%d Balls   %d Potions",party.balls,party.potions);
  const char*ab=abilityName(ability(&m));
  if(ab)label(*fight,85,73,ab,ink);
  label(*fight,14,92,phase==CHOOSE?"Choose your partner":s,ink);
  label(*fight,14,116,phase==CHOOSE?"A   Confirm":usingPotion?"Choose a hurt partner":"A   Lead     B   Back",ink);
  if(phase==ROSTER){snprintf(s,sizeof s,beaten(1001)?"Hall of Fame %d/8  $%d":beaten(338)?"Champion %d/8  $%d":"Badges %d/8   $%d",badgeCount(),vault.money);label(*fight,14,136,s,ink);}
 }else if(paired)pairScene();
 else{
  rect(*fight,0,55,240,105,0xde8f);
  monster(foe.n,0,158,0);monster(party.slot[0].n,1,16,55);
  health(foe,8,7);health(party.slot[0],110,70);
  rect(*fight,0,119,240,41,ink);
  for(int j=0;j<2;j++)label(*fight,8,122+17*j,message[j],paper);
 }
 for(int y=0;y<160;y++)memcpy(scene[y],fight[y],480);
 const char*titles[]={"","First partner","Battle","Moves","Bag","Switch","Party","Battle","Target"};
 ribbon(b,8,6,304,29);if(paired&&phase!=RESULT){
  snprintf(s,sizeof s,"%s   %d  %.12s %d/%d",titles[phase],active+1,dex[unit(active)->n].name,unit(active)->hp,maxhp(*unit(active)));
  caption(b,18,12,s,1);
 }else caption(b,18,12,titles[phase],1);
 if(phase==ROSTER&&hallCount())caption(b,170,12,"L   Hall of Fame",1);
 if(phase==CHOOSE){snprintf(s,sizeof s,"%d / %d",first/6+1,(STARTERS+5)/6);label(b,244,12,s,paper);}
 static const char*commands[]={"Fight","Bag","Pokemon","Run"};
 int count=choices();
 for(int i=first;i<count&&i<first+6;i++){
  int j=i-first,x=8+(j%2)*155,y=41+j/2*50;
  sub[0]=0;
  if(phase==CHOOSE)snprintf(s,sizeof s,"%s",dex[starters[i]].name);
  if(phase==SWITCH||phase==ROSTER){
   Mon m=party.slot[i];snprintf(s,sizeof s,"%s",dex[m.n].name);
   snprintf(sub,sizeof sub,"L%d %d/%d %s",m.level,m.hp,maxhp(m),ailmentLabel(conditions[i].kind));
  }
  if(phase==TARGET){
   int k=i==2?active^1:i+2;Mon m=*unit(k);
   snprintf(s,sizeof s,"%s %.11s",i==2?"Ally":i?"R":"L",m.hp?dex[m.n].name:"--");
   if(m.hp)snprintf(sub,sizeof sub,"%d/%d HP",m.hp,maxhp(m));
  }
  if(phase==COMMAND)snprintf(s,sizeof s,"%s",commands[i]);
  if(phase==RESULT)snprintf(s,sizeof s,"Continue");
  if(phase==ATTACK){
   Mon*m=paired?unit(active):party.slot;int id=m->move[i];
   snprintf(s,sizeof s,"%.16s",id?moves[id].name:"--");
   if(firstMove(m)<0&&!i)strcpy(s,"Struggle");
   else if(paired&&id&&canStrike(m,i)&&scope(id)>=BOTH)
    snprintf(sub,sizeof sub,"%s %dPP",scope(id)==FIELD?"All others":"Both foes",m->pp[i]);
   else if(id)snprintf(sub,sizeof sub,"%s %d/%d",canStrike(m,i)?"PP":"Unavailable",m->pp[i],moves[id].pp);
  }
  if(phase==SUPPLY){snprintf(s,sizeof s,"%s",wares[i]);snprintf(sub,sizeof sub,"x%d",*stock(i));}
  if(cursor==i)ribbon(b,x,y,149,46);else atlasBox(b,x,y,149,46,cream);
  label(b,x+8,y+(sub[0]?5:14),s,cursor==i?paper:ink);
  if(sub[0])label(b,x+8,y+24,sub,cursor==i?paper:pine);
 }
 if(paired&&lines&&((phase==COMMAND&&!active)||phase==RESULT)){
  atlasBox(b,8,144,304,91,cream);
  for(int j=0;j<lines;j++)label(b,16,150+20*j,history[j],ink);
 }
 if(phase==CHOOSE){
  ribbon(b,8,195,91,39);caption(b,45,206,"<",1);
  ribbon(b,104,195,112,39);caption(b,130,206,"Confirm",1);
  ribbon(b,221,195,91,39);caption(b,262,206,">",1);
 }else if(phase==ROSTER){
  ribbon(b,8,195,111,39);
  caption(b,17,206,format==0?"X  Normal":format==1?"X  Doubles":"X  Partner",1);
  ribbon(b,124,195,99,39);caption(b,135,206,usingPotion?"Cancel":"Y Potion",1);
  ribbon(b,228,195,84,39);caption(b,245,206,"B Back",1);
 }else if(phase==COMMAND&&paired&&active){
  ribbon(b,104,195,112,39);caption(b,128,206,"Undo",1);
 }else if(phase!=COMMAND&&phase!=RESULT){ribbon(b,104,195,112,39);caption(b,139,206,"Back",1);}
}
#ifdef __3DS__
static void battleInput(unsigned down){
 if(lessonCount){lessonInput(down);return;}
 if(hallInput(down))return;
 if(phase==ROSTER&&(down&KEY_Y)){usingPotion=!usingPotion&&party.potions;return;}
 if(phase==ROSTER&&(down&KEY_X)){format=(format+1)%3;return;}
 int n=choices();bool confirm=down&KEY_A,back=down&KEY_B;
 int delta=down&KEY_L?-6:down&KEY_R?6:0;
 if(down&KEY_TOUCH){
  touchPosition t;hidTouchRead(&t);
  if(t.py>=195&&t.py<234){
   if(phase==ROSTER){
    if(t.px>=8&&t.px<119){format=(format+1)%3;return;}
    if(t.px>=124&&t.px<223){usingPotion=!usingPotion&&party.potions;return;}
    if(t.px>=228)back=true;
   }else if(phase==CHOOSE){if(t.px<100)delta=-6;else if(t.px>=220)delta=6;else confirm=true;}
   else if(t.px>=104&&t.px<216)back=true;
  }else if(t.py>=41&&t.py<191&&t.px>=8&&t.px<312){
   int i=cursor/6*6+(t.py-41)/50*2+(t.px>=163);
   if(i<n){cursor=i;confirm=phase!=CHOOSE;}
  }
 }
 if(phase==CHOOSE&&delta){int pageNum=(cursor/6+(delta>0?1:4))%5;cursor=pageNum*6;}
 if(down&KEY_DRIGHT)cursor=(cursor+1)%n;
 if(down&KEY_DLEFT)cursor=(cursor+n-1)%n;
 if(down&KEY_DDOWN)cursor=(cursor+(n==2?1:2))%n;
 if(down&KEY_DUP)cursor=(cursor+2*n-(n==2?1:2))%n;
 if(back){
  if(phase==TARGET){panel(ATTACK);cursor=selected<0?0:selected;}
  else if(phase==COMMAND&&paired&&active){active=0;panel(COMMAND);announce("Action cancelled.","Choose again.");}
  else if(phase==ROSTER){if(usingPotion)usingPotion=false;else panel(WALK);}
  else if(phase==RESULT)action(0);
  else if(phase!=CHOOSE&&phase!=COMMAND)panel(COMMAND);
 }else if(confirm&&phase==ROSTER&&usingPotion)fieldPotion(cursor);
 else if(confirm)action(cursor);
}
#endif
