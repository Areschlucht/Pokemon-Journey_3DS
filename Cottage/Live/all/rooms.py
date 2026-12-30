exec(open('index.py').read())
import struct
from functools import lru_cache
unpack=lru_cache(None)(unpack)
out=open('/dev/shm/rooms.bin','wb')
entries=[];pieces=[]
for n in [6,397,7,8,388,9,11,4,5,16,137,138,169,168,237,131,132,159,173,174,175,180,181,133,158,184]:
 p,t,g=render(layout[n]);h,w=g.shape
 surf=g.copy()
 key=base+layout[n]
 name='Pokemon Center' if n in [6,397,7] else 'Mart' if n in [8,388] else 'House' if n in [9,11,4,5,16,137,138] else 'Hall'
 if n in [173,174,175]:name="Arena"
 if n in [131,132]:name="Ship"
 entries.append('{%#x,%d,"%s"}'%(key,out.tell(),name))
 def part(x,y,W,H,d,z,split,kind=0):
  assert x+W<=w and y+H<=h and split<H
  pieces.append('{%#x,%d,%d,%d,%d,%d,%d,%d,%d}'%(key,x,y,W,H,d,z,split,kind))
  Y,X=np.mgrid[y:y+H,x:x+W]
  surf[Y,X]=g[fy+Y%8,fx+X%8]
 fx,fy=40,48
 wall=32
 if n in [6,397,7]:
  fx,fy=40,72
  if n==7:
   for x in [0,96,160]:part(x,43,80,21,14,15,12)
   for x in [48,128,208]:part(x,19,16,53,22,32,8)
  else:
   part(65,44,110,20,16,17,10)
   part(33,11,30,29,13,31,4)
   for x in ([176,32] if n==397 else [176]):part(x,96,32,32,25,13,26,1)
 elif n in [8,388]:
  fx,fy=80,80
  part(0,60,48,20,15,17,11)
  part(48,24,16,56,39,19,48)
  part(16,92,32,19,13,17,11)
  for x in [112,128,160]:part(x,59,16,53,34,26,39)
  for x in [112,136]:part(x,19,24,21,12,24,4)
 elif n in [9,11,4,5,16]:
  fx,fy=32,48
  if n in [9,11]:part(16 if n==9 else 0,12,48,28,15,26,13)
  else:
   part(0,14,48,26,14,22,12)
   part(80,13,16,27,13,31,4)
  if n==9:part(128,12,48,28,15,26,13)
  fx,fy=(56,72) if n in [4,5,16] else (32,48)
  part(80,65,32,31,24,16,24,1)
  for x in [64,116]:
   for y in [64,80]:part(x,y,12,16,10,10,12,2 if x==64 else 3)
 elif n in [137,138]:
  fx,fy=48,48
  if n==137:
   part(8,85,24,43,32,16,36,1);part(62,83,20,29,26,9,24)
  else:
   part(0,37,48,27,18,16,21,1);part(62,35,20,29,26,9,24)
 elif n==237:
  fx,fy=80,80
  part(0,44,80,20,16,19,12);part(64,24,16,20,17,18,14)
  part(160,8,16,32,14,30,7)
  fx,fy=104,56
  part(128,64,32,32,26,16,26,1)
  for x in [113,161]:
   for y in [67,83]:part(x,y,14,13,11,10,10,1)
 elif n==131:
  fx,fy=32,48
  for x in [48,112,176]:part(x,61,32,83,74,18,76,1)
  for y in [65,97,129]:part(227,y,10,15,10,11,11,1)
 elif n==132:
  fx,fy=64,80
  part(16,53,48,27,21,17,21,1)
  part(80,49,16,15,12,11,11,1)
  part(112,19,16,29,13,29,4)
 elif n==159:
  fx,fy=80,80
  for x in [48,128]:
   part(x,78,32,18,14,17,12,1)
   part(x+1,70,29,8,8,12,3,5)
   part(x+1,99,14,13,11,10,10,1)
  fx,fy=96,48
  for x in [16,128]:part(x,11,64,29,15,32,5)
  for x,y in [(0,96),(16,128),(192,80),(176,128)]:
   for row in range(y,160,16):part(x,row,16,16,13,14,12)
 elif n in [173,174,175]:
  fx,fy=48,48
  for x in [32,160]:
   for y in [33,73,121]:part(x,y,16,39,14,34,10)
 elif n in [180,181]:
  fx,fy=48,48
  for x,y in ([(48,80),(128,80)] if n==180 else [(176,64),(176,112)]):
   part(x,y,32,31,26,16,26,1)
   for a1,b1 in ([(x-16,y+16),(x+36,y)] if x==48 else [(x-16,y),(x+36,y+16)]):
    part(a1,b1,12,16,11,10,12,2 if a1<x else 3)
   if n==180 and x==128:part(112,96,12,16,11,10,12,2)
   if n==181 and y==64:part(160,80,12,16,11,10,12,2)
 elif n==133:
  fx,fy=16,64
  for x in [32,160]:
   part(x,44,16,68,60,17,60)
   for y in [44,92]:part(48 if x==32 else 144,y,16,20,13,17,12)
 elif n==158:
  fx,fy=64,48
  part(144,11,64,29,15,32,5)
  part(128,89,16,71,64,16,62);part(144,89,64,21,14,16,13)
  for x in [33,81]:
   for y in [67,115]:part(x,y,14,13,11,10,10,1)
  for x,y in [(160,128),(176,112),(192,112)]:
   for row in range(y,160,16):part(x,row,16,16,13,14,12)
 elif n==184:
  fx,fy=24,56
  part(32,44,144,20,14,16,12)
  part(16,140,96,20,14,16,12);part(112,140,16,52,44,16,44)
 elif n==169:
  for y in [44,108]:part(32,y,144,20,14,16,12)
 else:
  fx,fy=16,64
  for x in [32,96]:part(x,24,16,136,119,22,128)
 pieces.append('{%#x,0,0,%d,32,4,34,5,4}'%(key,w))
 surf[:32]=surf[32:40].repeat(4,axis=0)
 out.write(struct.pack('<III',key,w,h)+p.tobytes()+g.tobytes()+np.full_like(g,128).tobytes()+surf.tobytes())
open(sys.argv[2]+'/roomdata.h','w').write('static const struct LayoutEntry indoorLayouts[]={\n'+',\n'.join(entries)+'};\nstatic const struct Furniture{unsigned id;int x,y,w,h,d,z,split,kind;} furniture[]={\n'+',\n'.join(pieces)+'};\n')
