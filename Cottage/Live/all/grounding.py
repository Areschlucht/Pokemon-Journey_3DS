"""Rebake contact and directional shadows in a JourneyStores field.bin copy."""
import numpy as np,struct,re,sys
from pathlib import Path
def bake(src,header,dest):
 sites={}
 for addr,x,y,k,_ in re.findall(r'\{(0x[0-9a-f]+),(\d+),(\d+),(\d+),(\d+)\}',Path(header).read_text()):
  sites.setdefault(int(addr,16),[]).append((int(x),int(y),int(k)))
 for addr,x,y in [(0x928a7cc,31,15),(0x928a7cc,30,23),(0x9218a3c,24,8),(0x9218a3c,24,15),(0x92b8ff0,19,6)]:
  sites.setdefault(addr,[]).append((16*x,16*y+66,3))
 with open(src,'rb') as f,open(dest,'wb') as out:
  while head:=f.read(12):
   addr,w,h=struct.unpack('<III',head);out.write(head+f.read(768))
   data=np.frombuffer(f.read(w*h*3),'u1').reshape(3,h,w).copy()
   art,z,surface=data
   # Remove the old rectangular building shadow, retaining nearby tree cover.
   for x,y,k in sites.get(addr,[]):
    width=64 if k in (1,2) else 80
    for j in range(max(y-64,0),min(h,y+23)):
     for i in range(x,min(w,x+width+43)):
      if z[j,i]&63 or z[j,i]>=128:continue
      if not any((int(z[j-t//2,i-t])&62)>t for t in range(2,min(42,i+1,2*j+1),2)
                 if not (x<=i-t<x+width and y-64<=j-t//2<=y+12)):
       z[j,i]=128
   for x,y,k in sites.get(addr,[]):
    cottage=k>=2; width=64 if k in (1,2) else 80
    left=x;right=x+width
    start=max(0,y-(58 if cottage else 63 if k else 70))
    end=y+(14 if cottage else 0)
    # Continue local ground texture beneath old sprite, without repeating a single scanline.
    for j in range(start,end):
     if j>=h:break
     lo=max(0,x-8);hi=min(w,right+8)
     row=art[min(h-1,end),lo:hi]
     surface[j,x:right]=np.roll(row,(j*7)%len(row))[:width]
     z[j,x:right]=128
    # Match the sun vector in height.py. Near-wall shade and diagonal eave shadow.
    for j in range(max(y-46,0),min(h,y+23)):
     for i in range(x-2,min(w,right+33)):
      if i<0 or z[j,i]&63:continue
      u=i-x;v=j-y
      if 0<=v<=8 and (k==3 and 16<=u<32 or k<2 and 24<=u<56):
       z[j,i]=0 if v<=6 else 64
       continue
      d=max(0,u-width+2,2*v)
      if d<=36 and u>=d-2 and v>=-43+d//2 and u<=width-2+d:
       shade=0 if d<=8 else 1
       z[j,i]=min(int(z[j,i]),64*shade)
      if cottage and (k==2 or u<16 or u>=32) and 0<=u<width and 6<=v<=11:z[j,i]=0
   out.write(data.tobytes())
if __name__=='__main__':bake(*sys.argv[1:])
