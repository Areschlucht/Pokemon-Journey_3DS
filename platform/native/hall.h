// Optional trailer after the original walk save. Newest team first.
enum { HALL_SIZE=10 };
struct Champions {int count,n[6],level[6];};
static struct Archive {uint32_t magic,total;struct Champions teams[HALL_SIZE];uint32_t check;} hall;
static bool hallOpen;
static int hallIndex;
static int hallCount(void){return hall.total>HALL_SIZE?HALL_SIZE:hall.total;}
static unsigned hallSum(const struct Archive*a){
 const unsigned char*p=(const unsigned char*)a;unsigned s=0;
 for(unsigned i=0;i<sizeof(*a)-4;i++)s=s*31+p[i];
 return s;
}
static void registerTeam(void){
 if(!party.count||beaten(1006))return;
 victories[125]|=64;
 memmove(hall.teams+1,hall.teams,(HALL_SIZE-1)*sizeof *hall.teams);
 struct Champions*t=hall.teams;
 *t=(struct Champions){.count=party.count};
 for(int i=0;i<t->count;i++){t->n[i]=party.slot[i].n;t->level[i]=party.slot[i].level;}
 hall.magic=0x48414c31;
 if(hall.total<999999)hall.total++;
 hall.check=hallSum(&hall);
}
static bool loadHall(int i){
 hall=(struct Archive){0};hallOpen=false;hallIndex=0;
 FILE*f=fopen(slots[i],"rb");if(!f)return false;
 struct Archive a;
 bool ok=!fseek(f,sizeof(struct Save),SEEK_SET)&&fread(&a,sizeof a,1,f)==1;
 fclose(f);
 if(!ok||a.magic!=0x48414c31||a.total>999999||a.check!=hallSum(&a))return false;
 for(unsigned j=0;j<a.total&&j<HALL_SIZE;j++){
  struct Champions*t=a.teams+j;
  if(t->count<1||t->count>6)return false;
  for(int k=0;k<t->count;k++)
   if(t->n[k]<1||t->n[k]>=1550||!dex[t->n[k]].hp||t->level[k]<1||t->level[k]>100)return false;
 }
 hall=a;return true;
}
