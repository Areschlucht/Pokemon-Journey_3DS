static Color portraits[PIC_COUNT][3][32][16];
static int talking=-1;
static int personAt(int x,int y){
 for(unsigned i=0;i<sizeof people/sizeof *people;i++){
  const struct Sign*t=&people[i].text;
  if(t->area==current&&t->x==x&&t->y==y)return i;
 }
 return -1;
}
static int facingPerson(void){
 if(remain)return -1;
 int x=px/16+vx[dir],y=py/16+vy[dir];
 int i=personAt(x,y);
 if(i<0&&validTile(current,x,y)&&(solid[y*areas[current].w+x]&3))
  i=personAt(x+vx[dir],y+vy[dir]);
 return i;
}
static int facingItem(void){return remain?-1:itemAt(px/16+vx[dir],py/16+vy[dir]);}
static void stamp(int x,int y,int frame,int d){
 int left=x*16-fieldOX,bottom=y*16+16-fieldOY;
 if(left>=240||left<=-16||bottom<=0||bottom>=192)return;
 for(int j=0;j<32;j++)for(int i=0;i<16;i++){
  int u=left+i,v=bottom+j-32;
  Color c=portraits[frame][d==1?0:d==0?1:2][j][d==2?15-i:i];
  if(c&&(unsigned)u<240&&(unsigned)v<160){scene[v][u]=c;actor[v][u]=1;}
 }
}
static void population(bool front){
 for(unsigned i=0;i<sizeof people/sizeof *people;i++){
  const struct Person*p=people+i;const struct Sign*t=&p->text;
  if(t->area!=current||(t->y*16+8>py)!=front)continue;
  int f=page>=0&&talking==(int)i?(dir^1):p->face;
  stamp(t->x,t->y,p->pic,f);
 }
 for(unsigned i=0;i<ITEMS;i++)if(current==loot[i].area&&!taken(i)&&(loot[i].y*16+8>py)==front)
  stamp(loot[i].x,loot[i].y,BALL_FRAME,1);
}
