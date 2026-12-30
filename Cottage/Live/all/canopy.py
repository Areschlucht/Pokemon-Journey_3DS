"""Generate an optional lighting-only field pack from the Stores build."""
from pathlib import Path
import numpy as np, struct,sys,hashlib
from grounding import bake
def apply(rom,source,header,dest):
 r=Path(rom).read_bytes()
 if hashlib.sha256(r).hexdigest()!='f203039d3247113186343ca2fd8778fb536a3cdd1678c0c6acd38902edef9beb':raise ValueError('Journey 1.0.3 required')
 if Path(source).resolve()==Path(dest).resolve():raise ValueError('Choose a separate output')
 bake(source,header,dest)
 count=0
 with open(dest,'r+b') as f:
  while head:=f.read(12):
   addr,w,h=struct.unpack('<III',head)
   f.seek(768+w*h,1)
   z=np.frombuffer(f.read(w*h),'u1').reshape(h,w).copy()
   ptr=struct.unpack_from('<I',r,addr-0x8000000+12)[0]
   ids=np.frombuffer(r,'<u2',w*h//256,ptr-0x8000000).reshape(h//16,w//16)&1023
   # Tree-local coordinates, using the same crown profiles as height.py.
   for start,row in [(14,0),(18,1),(26,2),(34,3)]:
    yy,xx=np.where((ids>=start)&(ids<start+(2 if row==0 else 4)))
    for y,x in zip(yy,xx):
     block=z[y*16:y*16+16,x*16:x*16+16]
     v,u=np.mgrid[:16,:16]
     v+=16*row;u+=16*int((ids[y,x]-start)%2)-16
     crown=np.clip(np.minimum(42-u*u//14-(v-25)**2//26,(62-v)*2),0,44)&62
     mask=(crown>0)&((block&63)==crown)
     light=block>>6
     # Left-facing crowns receive sun, right and lower edges darken.
     direction=u*3+v-25
     level=np.select([direction<-33,direction<24,direction<53],[3,2,1],0)
     level=np.minimum(level,np.where(light<2,light,3))
     block[mask]=crown[mask]|(level[mask]<<6)
     count+=int(mask.sum())
   f.seek(-w*h,1);f.write(z.tobytes());f.seek(w*h,1)
 # Apply only the two lighting bits. Leave every height, tile and palette intact.
 with open(source,'rb') as orig,open(dest,'r+b') as out:
  while head:=orig.read(12):
   addr,w,h=struct.unpack('<III',head);size=w*h
   out.write(head+orig.read(768+size))
   z0=np.frombuffer(orig.read(size),'u1');z1=np.frombuffer(out.read(size),'u1')
   out.seek(-size,1);out.write(((z0&63)|(z1&192)).tobytes());out.write(orig.read(size))
 print(count,'canopy samples processed')
if __name__=='__main__':apply(*sys.argv[1:])
