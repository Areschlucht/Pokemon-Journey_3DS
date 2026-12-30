s=open('model.c').read().split('static void draw(')[0]
s=s[s.index('#include "tiles.h"'):]
s=s.replace('static unsigned int frame[240][400];','static uint16_t *fieldFB;').replace('static float depth[240][400];','static float depths[160][240];').replace('static int room,flat;', 'static int room,variant,hx,hy;').replace('static float cs,sn,up,forward,scale;','')
a=s.index(' float x=a.x');b=s.index('\n}',a)
s=s[:a]+''' float x=hx+a.x-120,y=hy-a.y-80;
 if(variant==1)x-=a.x*.2f;
 float scale=1.f/(1.f-y/490.f);
 return (V){120+x*scale,80+(y*.78f-a.z*.91f)*scale,y+.05f*a.z,a.u,a.v};'''+s[b:]
s=s.replace('399,','239,').replace('239,fmaxf(a.y','159,fmaxf(a.y').replace('depth[y][x]','depths[y][x]').replace('frame[y][x]=tint(rgb,light);','rgb=tint(rgb,light);fieldFB[256*y+x]=((rgb>>8)&0xf800)|((rgb>>5)&0x7e0)|((rgb>>3)&31);')
a=s.index(' top(-180');b=s.index(' box(2,0',a);s=s[:a]+s[b:]
s=s.replace(' panel(16,-.15',' if(variant!=1)panel(16,-.15').replace('  int x=i?32:2,w=i?46:14;', '  if(variant==2)continue;\n  int x=i?32:2,w=i?46:(variant?30:14);')
s=s.replace('tile(x,-7,7.1,w,7,x,56,w,9);','tile(x,-7,7.1,w,7,i?x:2,56,i?w:14,9);')
s=s.replace('panel(2,-.05,0,76,26,2,46,76,10);','panel(2,-.05,0,76,26,2,46,76,10); if(variant==1)panel(2,-.1,0,34,26,36,46,34,10);')
s=s.replace('static int tex(', 'static int houseTex(').replace(':tex(u,v)',':houseTex(u,v)')
s+='\n#undef P\n#undef top\n#undef front\n#undef panel\n#undef tile\n'
open('geometry.h','w').write(s)
s=s.replace(' if(variant==1)x-=a.x*.2f;', '').replace('static void house(void){','''static void house(void){
 if(variant==1){
  box(2,0,0,60,41,26,0xcadbea);
  for(int i=0;i<2;i++)panel(2+30*i,-.2,0,30,23,34,46,30,10);
  front(2,-.3,22,60,4,0x798496);
  box(2,-7,0,60,7,7,0x967649);
  for(int i=0;i<2;i++){
   panel(2+30*i,-7.1,0,30,7,32,65,30,7);
   tile(2+30*i,-7,7.1,30,7,32,56,30,9);
  }
  for(int j=6;j<62;j+=8){
   box(j-3,-6,7.2,6,4,2,0x318e73);
   box(j-2,-5,9.2,4,3,1,j%3?0xffbe48:0x9bdffc);
   top(j,-4,10.3,1,1,0xfff3b2);
  }
  box(0,-3,25,64,47,2,0x46516a);
  quad(P(0,20,39),P(64,20,39),P(64,-3,27),P(0,-3,27),-1,256,0,20,64,25);
  quad(P(0,44,27),P(64,44,27),P(64,20,39),P(0,20,39),-1,245,0,10,64,6);
  box(0,18,38,64,4,2,0x467742);
  tile(0,18,40.1,64,4,0,16,64,4);
  box(32,9,33,16,14,13,0x9d763f);
  face(32,8.9,33,16,13,-2,256,48,23,16,12);
  box(31,8,45,18,16,2,0xe2a447);
  plane(32,9,47.1,16,14,-2,256,48,8,16,16);
  return;
 }''')
open('geometry.h','w').write(s)
