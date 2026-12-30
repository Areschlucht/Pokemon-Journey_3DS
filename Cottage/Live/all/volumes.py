import numpy as np,sys
from pathlib import Path
src=Path(sys.argv[1])
lines=(src/'forest.h').read_text().splitlines()
with open(src/'volume.h','w') as f:
 print('static const unsigned char volumeDepth[3][3072]={',file=f)
 for idx in [1,2,4]:
  w=48 if idx==4 else 32
  a=np.array([int(n) for n in lines[idx].split('={')[-1].strip('{},').split(',')]).reshape(-1,w)
  h=len(a)
  # Cross sections through each crown, tapering to the trunk.
  mask=a!=0
  dist=np.zeros_like(a)
  for i in range(w//2):
   p=np.pad(dist,1)
   dist[mask]=np.minimum.reduce([p[1:-1,:-2],p[1:-1,2:],p[:-2,1:-1],p[2:,1:-1]])[mask]+1
  y,x=np.indices(a.shape)
  r=w*.39
  z=np.sqrt(np.clip(2*r*dist-dist**2,0,None))
  z*=np.clip((h-y-3)/(h*.24),.2,1)
  z-=np.clip((h*.4-y)/(.4*h),0,1)*r*.85
  depth=np.where(mask,np.rint(z)+32,0).astype(int)
  print('{'+','.join(map(str,depth.flat))+'},',file=f)
 print('};',file=f)
