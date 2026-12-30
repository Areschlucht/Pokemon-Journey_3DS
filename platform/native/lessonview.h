static void lessonView(void){
 Mon*m=party.slot+lessons[0].slot;
 const struct Move*next=moves+lessons[0].id;
 Color*b=*menu;backdrop(b);
 rect(*fight,0,0,240,160,0xd75c);
 monster(m->n,0,8,14);
 char line[48];
 label(*fight,79,21,dex[m->n].name,ink);
 label(*fight,79,42,"wants to learn",ink);
 label(*fight,79,63,next->name,red);
 snprintf(line,sizeof line,"Power %d   PP %d",next->power,next->pp);
 label(*fight,14,100,line,ink);
 label(*fight,14,125,"Replace a move?",ink);
 for(int j=0;j<160;j++)memcpy(scene[j],fight[j],480);
 ribbon(b,8,6,304,29);caption(b,18,12,"Choose a move to forget",1);
 for(int i=0;i<5;i++){
  int x=i==4?64:8+i%2*155,y=i==4?182:43+i/2*66,w=i==4?192:149,h=i==4?46:60;
  bool selected=lessonChoice==i;
  if(selected)ribbon(b,x,y,w,h);else atlasBox(b,x,y,w,h,cream);
  Color c=selected?paper:ink;
  if(i==4){label(b,x+30,y+14,"Keep old moves",c);continue;}
  const struct Move*mv=moves+m->move[i];
  label(b,x+7,y+9,mv->name,c);
  snprintf(line,sizeof line,"Pow %d PP %d",mv->power,mv->pp);
  label(b,x+7,y+33,line,c);
 }
}
static void lessonTap(int x,int y){
 if(x>=64&&x<256&&y>=182&&y<228){resolveLesson(4);return;}
 if(x<8||x>=312||y<43||y>=169||(x-8)%155>=149||(y-43)%66>=60)return;
 resolveLesson(2*((y-43)/66)+(x-8)/155);
}
#ifdef __3DS__
static void lessonInput(unsigned down){
 if(down&KEY_TOUCH){touchPosition t;hidTouchRead(&t);lessonTap(t.px,t.py);return;}
 if(down&KEY_B){resolveLesson(4);return;}
 if(down&KEY_A){resolveLesson(lessonChoice);return;}
 if(down&KEY_DDOWN)lessonChoice=lessonChoice<2?lessonChoice+2:lessonChoice==4?0:4;
 else if(down&KEY_DUP)lessonChoice=lessonChoice==4?2:lessonChoice>=2?lessonChoice-2:4;
 else if((down&(KEY_DLEFT|KEY_DRIGHT))&&lessonChoice<4)lessonChoice^=1;
}
#endif
