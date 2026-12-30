#include <sys/stat.h>
#ifndef SAVE_DIR
#define SAVE_DIR "sdmc:/3ds/JourneyNative"
#endif
#include "duels.h"
#include "vault.h"
static int format;
static int badgeCount(void);
static uint8_t victories[128];
static bool beaten(int id){return (victories[id/8]>>(id%8))&1;}
static int badgeCount(void){int n=beaten(250);for(int i=314;i<=320;i++)n+=beaten(i);return n;}
struct Save {uint32_t magic,generation,area,x,y,d,options;uint8_t flags[(BYTES+3)&~3];struct Team team;uint8_t wins[128];struct Vault storage;struct Condition ailments[6];int meds[53];uint32_t check;};
static const struct Rival*rosterFor(int id){
 if(id==338)id+=beaten(1002)?1:beaten(1003)?2:0;
 return rivals+id;
}
static unsigned generation;
static const char *slots[]={SAVE_DIR "/walk0.bin",SAVE_DIR "/walk1.bin"};
#include "hall.h"
static unsigned sumSave(const struct Save*s){
 const unsigned char*p=(const unsigned char*)s;unsigned n=0;
 for(unsigned i=0;i<sizeof(*s)-4;i++)n=n*31+p[i];
 return n;
}
static bool readSlot(int i,struct Save*s){
 FILE*f=fopen(slots[i],"rb");if(!f)return false;
 memset(s,0,sizeof *s);
 size_t got=fread(s,1,sizeof *s,f);fclose(f);
 bool previous=got==sizeof(*s)-sizeof s->ailments-sizeof s->meds&&s->magic==0x4a4e0105;
 if(previous||(got==488&&s->magic==0x4a4e0104)||(got==360&&s->magic==0x4a4e0103)||(got==32&&s->magic==0x4a4e0101)||(got==56&&s->magic==0x4a4e0102)){
  uint32_t old;memcpy(&old,(unsigned char*)s+got-4,4);unsigned n=0;
  for(size_t j=0;j<got-4;j++)n=n*31+((unsigned char*)s)[j];
  if(old!=n)return false;
  memset(s->ailments,0,sizeof s->ailments);
  for(unsigned i=0;i<ITEMS;i++)if(loot[i].id>28&&loot[i].id<=52&&(s->flags[i/8]&(1u<<(i%8))))s->meds[loot[i].id]+=loot[i].qty;
  if(!previous)s->storage=(struct Vault){.money=START_FUNDS};
  if(got<488)memset(s->wins,0,sizeof s->wins);
  if(got<=56){
   if(got==32)memset(s->flags,0,sizeof s->flags);
   memset(&s->team,0,sizeof s->team);
   for(unsigned i=0;i<ITEMS;i++)if(s->flags[i/8]&(1u<<(i%8))){
    if(loot[i].id==1)s->team.balls+=loot[i].qty;
    if(loot[i].id==28)s->team.potions+=loot[i].qty;
   }
  }
  s->magic=0x4a4e0106;s->check=sumSave(s);got=sizeof *s;
 }
 for(int j=0;j<6;j++)if((unsigned)s->ailments[j].kind>FROZEN||(unsigned)s->ailments[j].turns>15)return false;
 for(int j=0;j<53;j++)if((unsigned)s->meds[j]>9999)return false;
 bool ok=got==sizeof *s;
 return ok&&validVault(&s->storage)&&goodTeam(&s->team)&&s->magic==0x4a4e0106&&s->check==sumSave(s)&&s->d<4&&validTile(s->area,s->x,s->y);
}
static bool restore(void){
 static struct Save a[2];bool ok[]={readSlot(0,a),readSlot(1,a+1)};
 int first=ok[1]&&(!ok[0]||a[1].generation>a[0].generation);
 for(int j=0;j<2;j++){
  int i=first^j;struct Save*s=a+i;
  if(!ok[i])continue;
  // Restore shutter and gate state before checking the saved tile.
  unsigned char previous[sizeof victories];memcpy(previous,victories,sizeof previous);
  memcpy(victories,s->wins,sizeof victories);
  if(current==s->area&&mapArt)refreshGates();
  bool placed=moveMap(s->area,s->x,s->y,s->d,false);
  if(!placed&&s->area==309)placed=moveMap(309,14,20,0,false);
  if(!placed){memcpy(victories,previous,sizeof previous);continue;}
  {
   memcpy(conditions,s->ailments,sizeof s->ailments);memcpy(medicine,s->meds,sizeof medicine);vault=s->storage;party=s->team;memcpy(victories,s->wins,sizeof victories);memcpy(collected,s->flags,BYTES);generation=s->generation;fieldEnabled=s->options&1;atlasShadows=s->options&2;format=((s->options>>2)&3)%3;checkpoint=(s->options>>8)&31;entrance=(s->options>>13)&4095;ropesUsed=(s->options>>25)&127;
   loadHall(i);refreshGates();notifyUser("Position restored");return true;
  }
 }
 return false;
}
static bool savePosition(void){
 if(remain){notifyUser("Stop walking to save");return false;}
 mkdir(SAVE_DIR,0777);
 static struct Save s;
 s.magic=0x4a4e0106;s.generation=generation+1;s.area=current;
 s.x=px/16;s.y=py/16;s.d=dir;s.options=fieldEnabled+2*atlasShadows+4*format+(checkpoint<<8)+(entrance<<13)+(ropesUsed<<25);
 memcpy(s.ailments,conditions,sizeof s.ailments);memcpy(s.meds,medicine,sizeof medicine);s.team=party;s.storage=vault;
 memcpy(s.wins,victories,sizeof victories);memcpy(s.flags,collected,BYTES);
 s.check=sumSave(&s);int i=s.generation&1;FILE*f=fopen(slots[i],"wb");
 bool ok=f&&fwrite(&s,sizeof s,1,f)==1;if(ok&&hall.total)ok=fwrite(&hall,sizeof hall,1,f)==1;if(f&&fclose(f))ok=false;
 static struct Save copy;
 if(ok&&hall.total){
  struct Archive stored;
  FILE*check=fopen(slots[i],"rb");
  ok=check&&!fseek(check,sizeof s,SEEK_SET)&&fread(&stored,sizeof stored,1,check)==1&&!memcmp(&stored,&hall,sizeof hall);
  if(check)fclose(check);
 }
 if(ok&&readSlot(i,&copy)&&!memcmp(&copy,&s,sizeof s)){generation++;notifyUser("Game saved");return true;}
 notifyUser("Save failed");return false;
}
