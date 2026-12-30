static uint16_t trainerPixels[20][16];
static unsigned char trainerMask[20][16];
static bool trainerReady;
static void captureTrainer(const uint16_t *p){
 int total=0;
 for(int y=0;y<20;y++)for(int x=0;x<16;x++)total+=actor[68+y][112+x];
 trainerReady=total>=40&&total<316;
 if(!trainerReady)return;
 for(int y=0;y<20;y++)for(int x=0;x<16;x++){
  trainerPixels[y][x]=p[(68+y)*256+112+x];
  trainerMask[y][x]=actor[68+y][112+x];
 }
}
static void drawTrainer(uint16_t *b,int cx,int cy){
 for(int pass=0;pass<2;pass++)for(int y=0;y<20;y++)for(int x=0;x<16;x++){
  if(trainerReady?!trainerMask[y][x]:abs(x-8)+abs(y-10)>3)continue;
  int r=1-pass;
  for(int j=cy+y-10-r;j<=cy+y-10+r;j++)for(int i=cx+x-8-r;i<=cx+x-8+r;i++)
   if(i>=11&&i<227&&j>=9&&j<193)b[j*512+i]=pass?(trainerReady?trainerPixels[y][x]:0xa92d):0xffff;
 }
}
