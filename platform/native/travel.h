#include <zlib.h>
#include "routes.h"
#define AREAS ((int)(sizeof areas/sizeof *areas))
static int current;
static unsigned char solid[7500];
static int px,py,fx,fy,dir,fd,remain,tx,ty,oldx,oldy;
static int vx[]={0,0,1,-1},vy[]={-1,1,0,0};
#include "terrain.h"
static bool leaping;
static bool isLedge(int pos,int d){
 int low=ledgeStart[current],high=ledgeStart[current+1],key=pos*4+d;
 while(low<high){
  int middle=(low+high)/2;
  if(ledgeTiles[middle]<key)low=middle+1;
  else high=middle;
 }
 return low<ledgeStart[current+1]&&ledgeTiles[low]==key;
}
static int ledgeLift(void){
 return leaping?remain*(32-remain)/32:0;
}
static int notice;
static const char *status;
static void notifyUser(const char*s){notice=100;status=s;}
static bool modeled(unsigned id){
 return id==0x928a7cc||id==0x9275504||id==0x928aa08||id==0x928a91c;
}
static bool voxelView(void){return fieldEnabled&&modeled(mapId);}
static void refreshGates(void);
static bool leagueDoor(int target);
static bool loadRoute(int index){
 if(index<0||index>=AREAS)return false;
 const struct Area*a=areas+index;
 if(a->id==mapId&&mapArt){current=index;return true;}
 int n=a->w*a->h;
 unsigned long bytes=768+257*n;
 unsigned char *raw=malloc(bytes),*z=malloc(a->size);
 FILE*f=fopen(DATA "routes.bin","rb");
 bool ok=f&&raw&&z&&!fseek(f,a->offset,SEEK_SET)&&fread(z,1,a->size,f)==(size_t)a->size&&uncompress(raw,&bytes,z,a->size)==Z_OK&&bytes==768+257*n;
 if(f)fclose(f);
 free(z);
 if(!ok){free(raw);return false;}
 if(modeled(a->id)){
  if(!loadField(a->id)){free(raw);return false;}
  memcpy(solid,raw+768,n);free(raw);
 }else{
  memcpy(solid,raw+768,n);
  for(int i=0;i<256;i++)for(int l=0;l<4;l++){
   int c=fieldTint((raw[3*i]<<16)|(raw[3*i+1]<<8)|raw[3*i+2],l==3?256:148+l*45);
   tones[l][i]=((c>>8)&63488)|((c>>5)&2016)|((c>>3)&31);
  }
  memmove(raw,raw+768+n,256*n);free(mapArt);mapArt=raw;
  mapW=a->w*16;mapH=a->h*16;mapId=a->id;isInterior=false;
 }
 current=index;refreshGates();return true;
}
static bool validTile(int k,int x,int y){
 return k>=0&&k<AREAS&&x>=0&&y>=0&&x<areas[k].w&&y<areas[k].h;
}
static bool moveMap(int k,int x,int y,int facing,bool door){
 if(!validTile(k,x,y))return false;
 int prev=current;
 if(!loadRoute(k)){notifyUser("Load failed");return false;}
 if(door&&(solid[y*areas[k].w+x]&3)&&y+1<areas[k].h)y++;
 if(solid[y*areas[k].w+x]&3){loadRoute(prev);return false;}
 px=fx=x*16+8;py=fy=y*16+8;dir=fd=facing;remain=0;leaping=false;return true;
}
static bool home(void){return moveMap(STARTCITY,32,21,0,false);}
#include "recovery.h"
static bool underground(int,int,int,int,int);
static bool travel(int d){
 int x=px/16,y=py/16,u=x+vx[d],v=y+vy[d];
 if(underground(x,y,u,v,d))return true;
 const struct Area*a=areas+current;
 static const int types[]={2,1,4,3};
 for(int i=a->start;i<a->start+a->count;i++){
  const struct Link*l=links+i;
  if(l->type==0){
   // A northern entrance or staircase can share its arrival tile with the return warp.
   bool onMat=x==l->x&&y==l->y&&d==1&&(!validTile(current,u,v)||(solid[v*a->w+u]&3));
   bool ahead=u==l->x&&v==l->y;
   if(!onMat&&!ahead)continue;
   bool floorLink=(current==64&&l->target==67)||current==67||(current==102&&l->target==106)||current==106||(current==116&&l->target==117)||current==117;
   if(ahead&&!floorLink&&d!=0&&validTile(current,u,v)&&!(solid[v*a->w+u]&3))continue;
   if(!leagueDoor(l->target))return true;
   int origin=current;if(moveMap(l->target,l->u,l->v,d,true)){rememberEntry(origin,i);return true;}
  }else if(l->type==types[d]&&!validTile(current,u,v)){
   int X=d<2?u-l->x:d==2?0:areas[l->target].w-1;
   int Y=d>=2?v-l->x:d==1?0:areas[l->target].h-1;
   if(moveMap(l->target,X,Y,d,false))return true;
  }
 }
 return false;
}
