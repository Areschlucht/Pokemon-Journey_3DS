import numpy as np,struct,sys,collections
from pathlib import Path
r=Path(sys.argv[1]).read_bytes()
def maps(src):
 with open(src,'rb') as f:
  while head:=f.read(12):
   addr,w,h=struct.unpack('<III',head);pal=f.read(768)
   data=np.frombuffer(f.read(3*w*h),'u1').reshape(3,h,w).copy()
   ptr=struct.unpack_from('<I',r,addr-0x8000000+12)[0]
   ids=np.frombuffer(r,'<u2',w*h//256,ptr-0x8000000).reshape(h//16,w//16)&1023
   yield addr,ids,data,head+pal
if __name__=='__main__':
 pairs=collections.Counter()
 for addr,t,(g,z,s),_ in maps(sys.argv[2]):
  mask=(t>=26)&(t<=33)
  for y,x in zip(*np.where(mask)):
   k=int(t[y,x]);other=x+1-2*(k%2);p=int(t[y,other]) if 0<=other<t.shape[1] else -1
   pairs[(k,p)]+=1
  if mask.any():print(hex(addr),mask.sum(),np.unique(g[mask.repeat(16,0).repeat(16,1)])[:20])
 print(pairs.most_common(45))
