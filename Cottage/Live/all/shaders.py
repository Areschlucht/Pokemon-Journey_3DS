from treelist import *
from audit import maps
out=open('/dev/shm/forest.bin','wb')
header=open('forest.h','w')
def line(s):print(s,file=header)
line('static const unsigned char crowns[][1536]={')
for n,y,x in [(344,34,8),(40,24,12)]:
 p,t,g=render(layout[n])
 m=g[(y-1)*16:(y+2)*16,x*16:x*16+32].copy()
 m[m>=12]=0
 # Remove painted ground oval. Keep a tapered trunk.
 v,u=np.indices(m.shape)
 m[(v>=37)&(abs(u-15.5)>np.maximum(4,12-(v-37)*3))]=0
 m[44:]=0
 if n==344:
  m[39:44,12:20]=7;m[39:43,13:17]=4
 m[(m>0)&(v<19)&(u+v<22)]+=16
 m[(m>0)&(u>23)&(v>15)&(v<36)]+=32
 line('{'+','.join(map(str,m.flat))+'},')
_,_,green=render(layout[108])
m=green[32:96,192:240].copy()
m[(m<177)|(m==190)|(m==189)]=0
m &= 15
v,u=np.indices(m.shape)
m[(m>0)&(u+v<35)]+=16
m[(m>0)&(u>34)&(v>22)]+=32
line('};\nstatic const unsigned char safari[3072]={'+','.join(map(str,m.flat)))
line('};\nstatic const struct Tree {uint32_t id;short x,y;unsigned char type;} trees[]={')
count=lost=areas=0
for addr,t,(g,z,s),head in maps('/dev/shm/lit.bin'):
 pri=words(addr-base,6)[4]
 if pri in (0x8ed5cb0,0x8cb80b8):
  c=(t>=26)&(t<=31)
  c[1:-1]|=np.isin(t[1:-1],[250,251])&np.isin(t[:-2],[480,481])&np.isin(t[2:],[34,35])
  blocks=c.copy()
  blocks[:-1]|=c[1:]&(((t[:-1]>=14)&(t[:-1]<=25))|np.isin(t[:-1],[480,481]))
  blocks[1:]|=c[:-1]&(t[1:]>=18)&(t[1:]<=41)
  mask=blocks.repeat(16,0).repeat(16,1)
  z[mask]=128
  yy,xx=np.where(mask)
  s[mask]=np.where((xx*17+yy*23+xx*yy)%47<2,12,13)
  seen=False
  for y,x in sorted({(y,x-int(t[y,x]%2)) for y,x in np.argwhere(c)}):
   if 0<=x and x+1<t.shape[1] and not (c[y,x] and c[y,x+1] and t[y,x]%2==0 and t[y,x+1]%2==1):
    lost+=1;continue
   X=(x+1)*16;Y=(y+2)*16-3
   line('{0x%x,%d,%d,%d},'%(addr,X,Y,int(pri==0x8cb80b8)))
   count+=1;seen=True
   a=max(0,X-14);b=min(z.shape[1],X+30);d=min(z.shape[0],Y+8)
   if d<=Y-12:continue
   patch=z[Y-12:d,a:b]
   v,u=np.ogrid[Y-12:d,a:b]
   patch[((u-X-8)**2+4*(v-Y+2)**2<400)&(patch==128)]=64
  areas+=seen
 if addr-base in layout[108:112]:
  mask=((t>=757)&(t<=807)).repeat(16,0).repeat(16,1)&(g>=177)&(g<=190)
  z[mask]=128;s[mask]=13
  for y,x in np.argwhere(np.isin(t,[758,774,801])):
   X=x*16+8;Y=y*16+30
   line('{0x%x,%d,%d,2},'%(addr,X,Y))
   a=max(0,X-18);b=min(z.shape[1],X+32);d=min(z.shape[0],Y+6)
   if d<=Y-14:continue
   patch=z[Y-14:d,a:b]
   v,u=np.ogrid[Y-14:d,a:b]
   patch[((u-X-6)**2+5*(v-Y+4)**2<550)&(patch==128)]=64
 out.write(head+g.tobytes()+z.tobytes()+s.tobytes())
line('};')
print(count,lost,areas)
