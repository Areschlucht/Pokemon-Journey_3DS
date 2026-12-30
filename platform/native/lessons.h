// Only earned moves require a decision. Initial and NPC moves use learnMove directly.
struct Lesson {int slot,id;};
static struct Lesson lessons[512];
static int lessonCount,lessonChoice;
static void offerMove(Mon*m,int id){
 if(!id||id>=1000||!moves[id].pp)return;
 for(int k=0;k<4;k++)if(m->move[k]==id)return;
 if(!m->move[3]){learnMove(m,id);return;}
 for(int j=0;j<party.count;j++)if(m==party.slot+j){
  for(int i=0;i<lessonCount;i++)if(lessons[i].slot==j&&lessons[i].id==id)return;
  if(lessonCount<512)lessons[lessonCount++]=(struct Lesson){j,id};
  return;
 }
}
static void resolveLesson(int choice){
 if(!lessonCount)return;
 struct Lesson l=lessons[0];
 if((unsigned)choice<4&&l.slot<party.count){
  Mon*m=party.slot+l.slot;
  m->move[choice]=l.id;m->pp[choice]=moves[l.id].pp;
 }
 --lessonCount;memmove(lessons,lessons+1,lessonCount*sizeof *lessons);
 lessonChoice=0;
}
static void swapLessons(int a,int b){
 for(int i=0;i<lessonCount;i++){
  int*j=&lessons[i].slot;
  if(*j==a)*j=b;else if(*j==b)*j=a;
 }
}
