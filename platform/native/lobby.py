# Rebuild the corrupted Celadon entrance from the supplied basement tiles.
from pathlib import Path
import zlib
p=Path('romfs/routes.bin')
lines=Path('routes.h').read_text().splitlines(True)
w,h,o,n=map(int,lines[49].split(',')[1:5])
src=zlib.decompress(p.read_bytes()[o:o+n])
data=src[768+w*h:]
out=bytearray(30*22*256)
mask=bytearray([1]*660)
def stamp(x,y,u,v,walk=False):
 mask[y*30+x]=0 if walk else 1
 for j in range(16):
  a=((y*16+j)*30+x)*16;b=((v*16+j)*w+u)*16
  out[a:a+16]=data[b:b+16]
for x in range(30):
 for y in range(22):
  stamp(x,y,0,0)
  if y==11:stamp(x,y,14,0)
  if y==12:stamp(x,y,12,1)
  if 13<=y<=20:stamp(x,y,14,4,0<x<29)
  if y==21 and x in [14,15]:stamp(x,y,14,4,True)
for x in [0,29,9,20]:
 for y in [13,15,17,19]:
  stamp(x,y,10,12);stamp(x,y+1,10,13)
for x in [14,15]:stamp(x,12,13,1)
for x in [18,19]:
 for y in [12,13,14]:stamp(x,y,x,y-11,y>12)
raw=zlib.compress(src[:768]+mask+out,3)
line=lines[311].split(',')
o=int(line[3])
if o+int(line[4])!=p.stat().st_size:o=p.stat().st_size
with p.open('r+b') as f:f.seek(o);f.write(raw);f.truncate()
line[3:5]=map(str,[o,len(raw)])
lines[311]=','.join(line)
Path('routes.h').write_text(''.join(lines))
