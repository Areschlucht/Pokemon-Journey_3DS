from pathlib import Path
import numpy as np,subprocess
exec(Path('art.py').read_text().split('# Viridian')[0])
p,t,g=render(19441612)
_,_,room=render(0x1275504)
maps=[g[240:312,496:576],g[96:168,496:560],room[:128,:],render(0x1218a3c)[2][128:192,384:464]]
s=Path('model.c').read_text().split('static void draw(')[0]
s='static int angle;\n'+s
a=s.index(' float x=a.x');b=s.index('\n}',a)
s=s[:a]+''' float x=a.x,y=a.y,z=a.z;
 return (V){room?x:x+(angle*1.6f+(40-x)*.16f)*y/44.f,room?143-y-z*.90f:66-y*.79f-z*.82f,z+y*-.7f,a.u,a.v};'''+s[b:]
a=s.index(' top(-180');b=s.index(' box(2,0',a);s=s[:a]+s[b:]
s=s.replace('static void house','static int small;\nstatic void house').replace(' panel(16,-.15',' if(!small)panel(16,-.15')
s=s.replace('int x=i?32:2,w=i?46:14;', 'int x=i?32:2,w=i?46:(small?30:14);')
s=s.replace('tile(x,-7,7.1,w,7,x,56,w,9);','tile(x,-7,7.1,w,7,i?x:2,56,i?w:14,9);')
s=s.replace('panel(2,-.05,0,76,26,2,46,76,10);','panel(2,-.05,0,76,26,2,46,76,10); if(small)panel(2,-.1,0,34,26,36,46,34,10);')
s+='''
int main(){
 for(int i=0;i<3;i++)for(angle=-4;angle<=(i==2?-4:4);angle++){
  small=i==1;room=i==2;
  for(int y=0;y<240;y++)for(int x=0;x<400;x++){frame[y][x]=0;depth[y][x]=-10000;}
  if(room)interior();else house();
  for(int y=0;y<(room?128:72);y++)for(int x=0;x<(room?176:small?64:80);x++){
   unsigned c=frame[y][small&&x>=24?x+16:x];
   fwrite(&c,4,1,stdout);
  }
 }
}
'''
Path('projection.c').write_text(s)
subprocess.run(['cc','-O2','projection.c','-lm','-o','bake'],check=True)
raw=subprocess.check_output(['./bake'])
f=open('models.h','w')
keys=[]
for n,m in enumerate(maps):
 h,w=m.shape
 if n==3:raw=standard
 length=h*w*(9 if n!=2 else 1)
 baked=np.frombuffer(raw,'<u4',length).reshape(-1,h,w).copy();raw=raw[length*4:]
 if n==0:standard=baked[:,:64,:].tobytes()
 if n!=2:
  baked[:,:8]=0
  baked[:,(m<=14) & (np.indices(m.shape)[0]<46)]=0
  baked[(baked==0)&(m>14)&(np.indices(m.shape)[0]>=8)]=0xb4ac7b
  if n==3:baked[:,46:]=0
 else:
  # Preserve the live game's floor and rug outside the furniture.
  y,x=np.indices(m.shape)
  baked[:,(y>=55)&~(((x>=63)&(x<130)&(y>=65)&(y<113))|((x<16)|(x>=160))&(y>98))]=0
  baked[:,(x>95)&(y>=32)&(y<=55)]=0
  baked[:,(x>=63)&(x<130)&(y>=65)&(y<113)&(baked[0]==0x498c52)]=0x843328
  baked[:,(x>=63)&(x<130)&(y>=65)&(y<113)&((baked[0]==0x843328)|(baked[0]==0x498c52)|((baked[0]>>8&255)>(baked[0]>>16)+18)&((baked[0]&255)<145))]=0x963c2b
  baked[:,(y>=108)&(x>=63)&(x<130)]=0
 baked=baked.reshape(-1,w)
 def array(t,name,arr):
  print('static const '+t+' '+name+str(n)+'[]={',file=f)
  for line in arr:print(','.join(map(str,line))+',',file=f)
  print('};',file=f)
 array('uint8_t','src',m)
 array('uint16_t','mesh',((baked>>8)&63488)|((baked>>5)&2016)|((baked>>3)&31))
 # Index high-entropy 16x2 strips by a color-independent transition mask.
 for y in range(8 if n!=2 else 1,h-1):
  for x in range(0,w-15,4):
   a=m[y:y+2,x:x+16]
   k=sum(int(i)<<j for j,i in enumerate(a[0,1:]!=a[0,:-1]))
   v=sum(int(i)<<j for j,i in enumerate(a[0]!=a[1]))
   if 4<=k.bit_count()<=12 and 2<=v.bit_count()<=14:keys.append((k,v,n,x,y))
from collections import Counter
cnt=Counter(a[:2] for a in keys)
valid=[a for a in keys if cnt[a[:2]]<=5]
print(Counter(a[2] for a in valid))
print('static const struct Anchor {uint16_t v,next;uint8_t n,x,y;} anchors[]={ {0,0,0,0,0},',file=f)
chain=[0]*32768
for i,(k,v,n,x,y) in enumerate(valid,1):
 print('{%d,%d,%d,%d,%d},'%(v,chain[k],n,x,y),file=f);chain[k]=i
print('};\nstatic const uint16_t heads[32768]={',file=f)
for i,c in enumerate(chain):
 if c:print('[%d]=%d,'%(i,c),file=f)
print('};',file=f)
for n in range(3):print(n,[(k,v,x,y) for k,v,m,x,y in valid if m==n][:8])
