exec(open('index.py').read())
import os,struct
def ptr(j):return struct.unpack_from('<I',r,j)[0]-0x8000000
def warps(j):
 e=ptr(j+4);w=ptr(e+8)
 return [struct.unpack_from('<hhBbBB',r,w+8*i) for i in range(r[e+1])]
os.chdir(os.environ['N'])
tiles=open('romfs/tiles.bin','rb').read()[:2800]
data=open('romfs/field.bin','rb').read()[:2151180]
assert len(data)==12+768+896*800*3
links=[];entries=[]
for idx,(x,y,_,slot,mid,group) in enumerate(warps(0x12c6c5c)):
 assert group==39
 j=ptr(0x12c8b6c+4*mid);addr=ptr(j)
 exits=warps(j);u,v=exits[slot][:2]
 assert all(z[3:]==(idx,1,37) for z in exits)
 W,H,_,q=struct.unpack_from('<IIII',r,addr)
 p,t,g=render(addr);h,w=g.shape
 assert (W*16,H*16)==(w,h)
 links.append('{%#x,%d,%d,%d,%d,%d,%d,%d,"%s"}'%(addr+base,x,y+1,u,v,min(e[0] for e in exits),max(e[0] for e in exits),len(tiles),['Home','Gym','School','Mart','Pokemon Center'][mid]))
 entries.append('{%#x,%d,""}'%(addr+base,len(data)))
 surf=g.copy()
 if mid in [3,4]:
  import re
  template='0x92118e4' if mid==3 else '0x92b6180'
  for line in open('../roomdata.h'):
   if not line.startswith('{'+template+',') or '"' in line:continue
   X,Y,A,B,d,z,s,k=map(int,re.findall('[0-9]+',line.split(',',1)[1]))
   if k==4:continue
   fy,fx=(80,80) if mid==3 else (72,40)
   J,I=np.mgrid[Y:Y+B,X:X+A];surf[J,I]=g[fy+J%8,fx+I%8]
 data+=struct.pack('<III',addr+base,w,h)+p.tobytes()+g.tobytes()+np.full_like(g,128).tobytes()+surf.tobytes()
 tiles+=bytes(i>>10 for i in struct.unpack_from('<%dH'%(W*H),r,q-base))
 print(mid,x,y,u,v,tiles[800*0+(y+1)*56+x],tiles[-W*H+v*W+u])
open('romfs/field.bin','wb').write(data)
open('romfs/tiles.bin','wb').write(tiles)
open('links.h','w').write('static const struct Door{unsigned id;int x,y,u,v,left,right,offset;const char*name;} doors[]={\n'+',\n'.join(links)+'};\n#define TILECOUNT %d\n'%len(tiles))
open('services.h','w').write(open('../services.h').read().split('storeMaps[]={')[0]+'storeMaps[]={\n{0x928a7cc,0,"Viridian City"},\n'+',\n'.join(entries)+'};\n')
