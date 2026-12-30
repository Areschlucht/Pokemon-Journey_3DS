// Floor coordinates are local to the upper cave. The lower room is four tiles wider.
static unsigned cracks;
static int thinIce(int x,int y){
 static const unsigned char tiles[][2]={{8,3},{10,5},{15,5},{16,9},{8,9},{9,9},{8,10},{9,10},{8,14}};
 for(unsigned i=0;i<sizeof tiles/2;i++)if(x==tiles[i][0]&&y==tiles[i][1])return 1<<i;
 return 0;
}
static bool breakIce(void){
 if(current!=116)return false;
 int x=px/16,y=py/16,bit=thinIce(x,y);
 if(!bit)return false;
 if(cracks&bit)return moveMap(117,x+2,y,1,false);
 cracks|=bit;
 notifyUser("The ice cracked!");
 return false;
}
static bool mansionSwitch(void){
 if(remain||current<64||current>67||beaten(1004))return false;
 int x=px/16+vx[dir],y=py/16+vy[dir];
 return current==64?(x==5&&y==5):current==65?(x==2&&y==16):current==66?(x==12&&y==5):
 ((x==27&&y==5)||(x==24&&y==29));
}
static void openMansion(void){
 if(!beaten(1004))return;
 static const int gates[][4]={{64,22,10,3},{64,27,25,3},{64,32,25,3},{65,24,14,3},{66,17,11,3},{67,20,22,3}};
 for(unsigned i=0;i<sizeof gates/sizeof *gates;i++){
  const int*g=gates[i];
  if(current==g[0])for(int j=0;j<g[3];j++)for(int k=0;k<2;k++)
   openFloor(g[1]+j,g[2]+k,g[1]+j,g[2]+2);
 }
}
// Icefall Cave B1F (layout 0x927bbb8). Each bit is a floor cell with
// metatile 0x34b, behavior 0x20. The three painted edge tiles are dry land.
static bool slipperyIce(int x,int y){
 static const unsigned char rows[]={
  0x1c,0x3d,0x39,0x3b,0x3f,0x3f,0x3d,0x37,0x2b,0x3f,0x3f,0x39
 };
 return current==117&&x>=14&&x<=19&&y>=2&&y<=13&&
        (rows[y-2]&(1u<<(x-14)));
}
