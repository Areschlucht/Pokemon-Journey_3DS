from treelist import *
from functools import lru_cache
import treelist
treelist.unpack=lru_cache(None)(unpack)
extra={n for n,i in enumerate(layout) if words(i,6)[4] in (0x8ed5cb0,0x8cb80b8) and np.isin(idsFor(i),range(26,34)).any()}
from sites import *
from models import model
from forestheight import relief
from regions import regions
register(layout)
names.update(regions(a,r,layout,base))
slots={int(l.split()[-2],16):int(l.split()[0]) for l in open('coverage.txt')}
cottages={344:[(31,6,4),(31,15,5),(30,23,5)],40:[(24,8,5),(24,15,5)],401:[(19,6,5)]}
dst=open('/dev/shm/forestbase.bin','wb')
header=open('forestservices.h','w')
def line(s):print(s,file=header)
line('struct ShopQuad { float xyz[12]; int tex[4],color,light; };')
for style,w,h in [('Center',80,80),('Mart',64,64),('Window',64,80)]:
 line('static const struct ShopQuad mesh'+style+'[]={')
 for row in model(w,h,style):
  xyz=','.join(str(v) for pt in row[:4] for v in pt)
  t,l=row[-2:]
  tint=-3 if type(t)==list else int(t[1:],16)
  uv=','.join(map(str,t if tint<0 else [0,0,1,1]))
  line('{{%s},{%s},%d,%d},'%(xyz,uv,tint,round(l*256)))
 line('};')
line('static const struct StoreSite {uint32_t id; int x,y,mart,clip;} storeSites[]={')
line('{0x928a7cc,496,162,2,0},')
for n,x,y,j in matches:
 line('{0x%x,%d,%d,%d,%d},'%(base+layout[n],x*16,y*16+64,j,16 if not j and not y else 0))
line('};')
line('static const struct LayoutEntry {uint32_t id,offset;const char *name;} storeMaps[]={')
for n in sorted({108,109,110,111}|extra|set(h[0] for h in matches)|set(cottages)|{layout.index(0x1275504)}):
 addr=layout[n]
 pal,ids,grid=render(addr);h,w=grid.shape
 print(n,w,h)
 line('{0x%x,%d,"%s"},'%(base+addr,dst.tell(),names.get(n,'').split(' ·')[0].replace('  ',' ')))
 slot=slots.get(addr,0)
 data=relief(ids,grid,towns.get(slot,(0,[]))[1],slot) if slot else bytes([128])*grid.size+grid.tobytes()
 z,surface=np.frombuffer(data,'u1').reshape(2,h,w).copy()
 for x,y,width in cottages.get(n,[]):
  x*=16;y*=16;width*=16
  z[y+8:y+80,x:x+width]=128;z[y+8:y+74,x:x+width]=64
  surface[y+8:y+80,x:x+width]=grid[y+76,x:x+width]
 for m,x,y,mart in matches:
  if m!=n:continue
  x*=16;y*=16;b=x+(64 if mart else 80);end=y+64
  start=max(0,y+(1 if mart else -6))
  surface[start:end,x:b]=grid[min(end,h-1),x:b]
  z[start:end,x:b]=64
 dst.write(struct.pack('<III',addr+base,w,h)+pal.tobytes()+grid.tobytes()+z.tobytes()+surface.tobytes())
line('};')
