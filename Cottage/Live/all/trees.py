import sys,struct,numpy as np
from pathlib import Path
r=Path(sys.argv[1]).read_bytes()
with open(sys.argv[2],'rb') as f,open(sys.argv[3],'wb') as out:
 while head:=f.read(12):
  addr,w,h=struct.unpack('<III',head);out.write(head+f.read(768))
  art,z,s=np.frombuffer(f.read(w*h*3),'u1').reshape(3,h,w).copy()
  ptr=struct.unpack_from('<I',r,addr-0x8000000+12)[0]
  ids=np.frombuffer(r,'<u2',w*h//256,ptr-0x8000000).reshape(h//16,w//16)&1023
  blocks=(ids>=26)&(ids<=33)
  centers=blocks.copy()
  shore=np.zeros_like(blocks)
  shore[1:-1]=np.isin(ids[1:-1],[250,251])&np.isin(ids[:-2],[480,481])&np.isin(ids[2:],[34,35])
  centers|=shore;blocks|=shore;blocks[:-1]|=shore[1:]
  blocks[:-1]|=centers[1:]&(ids[:-1]>=14)&(ids[:-1]<=25)
  blocks[1:]|=centers[:-1]&(ids[1:]>=18)&(ids[1:]<=41)
  mask=blocks.repeat(16,0).repeat(16,1)&((z&1)==0)
  z[mask]=64;s[mask]=13
  for y,x in zip(*np.where(centers)):
   top=y*16-16
   for j in range(16):
    i=x*16+j;u=(ids[y,x]%2)*16+j-15.5
    a=max(0,top+int(abs(u)**1.55*.26))
    b=min(h,top+34)
    if y+1<len(ids) and 34<=ids[y+1,x]<=41:b=top+48
    while b>a and art[b-1,i] in (12,13,14):b-=1
    while a<b and art[a,i] in (12,13,14):a+=1
    if b-a<6:continue
    k=b-1
    if not blocks[k//16,x]:k=min(h-1,top+31);b=k+1
    height=min(62,b-a-1,k)&62
    z[k,i]=129+height
  out.write(art.tobytes()+z.tobytes()+s.tobytes())
