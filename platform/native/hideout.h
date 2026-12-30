// Port-specific entrance. The original room's tile data does not decode correctly.
static bool ventFacing(void){
 return current==309&&!remain&&dir==0&&py/16==13&&(px/16==14||px/16==15);
}
static bool liftExit(int floor){
 static const int landing[][3]={{47,24,26},{48,28,17},{50,21,24}};
 if(current!=51||(unsigned)floor>=3)return false;
 const int*p=landing[floor];
 return moveMap(p[0],p[1],p[2],1,false);
}
static bool underground(int x,int y,int u,int v,int d){
 if(current==51&&d==1&&y==5)return liftExit(x<=1?0:x==2?1:2);
 if(current==309&&d==0&&v==13&&(u==18||u==19)){
  if(!beaten(1005)){notifyUser("Check the wall vents.");return true;}
  return moveMap(47,12,3,1,false);
 }
 if(current==47&&u==12&&v==2)return moveMap(309,18,15,1,false);
 return false;
}
