from height import relief
from towns import towns
import ctypes as ct,base64,io,json
exec(open('art.py').read())
exec(open('scan.py').read())
fn=ct.CDLL('/tmp/gallery.so').preview
def ptr(a):return ct.c_void_p(a.ctypes.data)
def png(im):
 b=io.BytesIO();im.save(b,'PNG');return 'data:image/png;base64,'+base64.b64encode(b.getvalue()).decode()
cards=[]
def add(name,kind,x,y,W,H,tag):
 cx,cy=x+W//2,y+H//2
 dest=np.zeros((160,256),'u2')
 fn(addr+base,w,h,ptr(pal),ptr(grid),ptr(z),ptr(surface),cx,cy,ptr(dest))
 pic=Image.frombytes('RGB',(240,160),dest.tobytes(),'raw','BGR;16',512)
 ref=Image.fromarray(pal[grid[y:y+H,x:x+W]])
 code=kind+str(len(cards)+1).zfill(3)
 extras=[]
 if W>207 or H>140:
  import math
  nx,ny=math.ceil(W/196),math.ceil(H/128)
  for yy in range(ny):
   for xx in range(nx):
    fn(addr+base,w,h,ptr(pal),ptr(grid),ptr(z),ptr(surface),int(x+W*(xx+.5)/nx),int(y+H*(yy+.5)/ny),ptr(dest))
    extras.append(png(Image.frombytes('RGB',(240,160),dest.tobytes(),'raw','BGR;16',512)))
 cards.append([code,name,tag,png(ref),png(pic),hex(addr+base),x//16,y//16,extras])
models={0x128a7cc:[(31,6,4),(31,15,5),(30,23,5)],0x1218a3c:[(24,8,5),(24,15,5)],0x12b8ff0:[(19,6,5)]}
for line in open('coverage.txt').readlines()+['0 Northern cottages 0x1218a3c 2']:
 n,*parts,off,_=line.split();slot=int(n);addr=int(off,16)
 houses=towns.get(slot,(0,[]))[1].copy()
 for x,y,b in models.get(addr,[]):
  if (x,y,b,5) not in houses:houses.append((x,y,b,5))
 if not houses:continue
 pal,ids,grid=render(addr);h,w=grid.shape
 data=relief(ids,grid,towns.get(slot,(0,[]))[1],slot)
 z,surface=np.frombuffer(data,'u1').reshape(2,h,w).copy()
 for x,y,b in models.get(addr,[]):
  x*=16;y*=16;b*=16
  z[y+8:y+80,x:x+b]=128;surface[y+8:y+80,x:x+b]=grid[y+76,x:x+b]
 for x,y,b,d in houses:
  add(' '.join(parts).title(),'H',16*x,16*y,16*b,16*d,'Cottage mesh' if (x,y,b) in models.get(addr,[]) else 'Roof and wall study')
print(len(cards),flush=True)
for addr in sorted(i for i,v in rooms.items() if v==8):
 pal,ids,grid=render(addr);h,w=grid.shape
 cells=np.frombuffer(r,'<u2',ids.size,words(addr,6)[3]-base).reshape(ids.shape)
 solid=(cells&3072)!=0
 z=np.full_like(grid,128);surface=grid.copy()
 for j,i in zip(*np.where(solid)):
  a,b=j*16,i*16
  level=28 if j==0 else 12
  if j+1<len(ids) and solid[j+1,i]:level=24
  z[a:a+16,b:b+16]=128+level
  if j+1==len(ids) or not solid[j+1,i]:
   z[a+15,b:b+16]=129+min(level,a+14)
   surface[a:a+15,b:b+16]=grid[a+np.arange(15)//3,b:b+16]
  if b+16<w and not solid[j,i+1]:z[a:a+16,b+16:b+19]=64
 add('Interior '+str(hex(addr)),'I',0,0,w,h,'Kitchen mesh' if addr==0x1275504 else 'Furniture and wall study')
json.dump(cards,open('/tmp/cards','w'))
print(len(cards))
