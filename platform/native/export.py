import os,sys,struct,zlib,re,functools
exec(open('art.py').read())
unpack=functools.lru_cache(None)(unpack)
def ptr(i):return words(i,1)[0]-base
root=0x12c8e30
nodes={}
for group in range(34,76):
 lo=ptr(root+group*4);hi=ptr(root+group*4+4) if group<75 else root
 for m,h in enumerate(range(lo,hi,4)):
  j=ptr(h)
  if j>0 and j<len(r):nodes[group,m]=j
print(len(nodes))
nodes[37,42]=nodes.pop((37,42))
nodes[37,35]=nodes.pop((37,35))
names={int(k,16)-base:v for k,v in re.findall(r'\{(0x\w+),\d+,"([^"]+)"',open(os.environ['N']+'/../services.h').read())}
names.update({0x1275504:'Home',0x1213fdc:'Gym',0x1273378:'School',0x128aa08:'Mart',0x128a91c:'Pokemon Center'})
maps={};offsets={};warps={};edges={}
out=open('/dev/shm/routes.bin','wb')
for key,j in nodes.items():
 addr=ptr(j)
 if not 0<addr<len(r):continue
 w,h,_,q=words(addr,4)
 if not (0<w<=150 and 0<h<=(160 if key in ((37,42),(37,35)) else 150) and w*h<=7500):continue
 try:
  e=ptr(j+4);c=ptr(j+12)
  warps[key]=[struct.unpack_from('<hhBbBB',r,ptr(e+8)+8*i) for i in range(r[e+1])] if e>0 else []
  edges[key]=[struct.unpack_from('<IiBB',r,ptr(c+4)+12*i) for i in range(words(c,1)[0])] if c>0 else []
  if addr not in offsets:
   p,t,g=render(addr)
   collision=(np.frombuffer(r,'<u2',w*h,q-base)>>10).astype('u1')
   raw=p.tobytes()+collision.tobytes()+g.tobytes()
   block=zlib.compress(raw,3)
   offsets[addr]=out.tell(),len(block)
   out.write(block)
  maps[key]=addr,w,h,*offsets[addr]
 except Exception as ex:print('skip',key,ex)
print(len(maps),len(offsets),out.tell())
keys=list(maps);links=[];rows=[]
for k,(a,w,h,o,size) in maps.items():
 start=len(links)
 for x,y,z,slot,m,group in warps[k]:
  dest=group,m
  if dest not in maps or not 0<=slot<len(warps[dest]):continue
  u,v=warps[dest][slot][:2]
  links.append((0,x,y,keys.index(dest),u,v))
 for d,shift,group,m in edges[k]:
  if (group,m) in maps and 1<=d<=4:links.append((d,shift,0,keys.index((group,m)),0,0))
 rows.append('{%#x,%d,%d,%d,%d,%d,%d,"%s"}'%(a+base,w,h,o,size,start,len(links)-start,("Route %d"%(k[1]-18-(k[1]>=40))) if k[0]==37 and 19<=k[1]<=44 else names.get(a,"Journey")))
 if k==(37,1):print('viridian',links[start:])
with open(os.environ['N']+'/routes.h','w') as f:
 print('#define STARTCITY',keys.index((37,1)),file=f)
 print('static const struct Area {unsigned id;int w,h,offset,size,start,count;const char*name;} areas[]={\n'+',\n'.join(rows)+'};',file=f)
 print('static const struct Link {int type,x,y,target,u,v;} links[]={\n'+',\n'.join('{%d,%d,%d,%d,%d,%d}'%l for l in links)+'};',file=f)
print(len(links))
