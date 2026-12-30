from smol import unpack
import hashlib,sys,struct
import numpy as np
from PIL import Image

r=open(sys.argv[1],'rb').read()
if hashlib.sha256(r).hexdigest()!='f203039d3247113186343ca2fd8778fb536a3cdd1678c0c6acd38902edef9beb':
    sys.exit('Expected Journey v1.0.3')
base=0x8000000
def words(off,n):
    return struct.unpack_from('<'+'I'*n,r,off)
def render(off):
    w,h,_,grid,pri,sec=words(off,6)
    tiles=[]
    palettes=[]
    blocks=[]
    for ptr,start,count in [(pri,0,640),(sec,640,384)]:
        flags,t,p,m=words(ptr-base,4)
        if flags&1:
            raw=np.frombuffer(unpack(r,t-base).ljust(count*32,b"\0"),"u1",count*32)
        else:raw=np.frombuffer(r,'u1',count*32,t-base)
        tiles.append(np.stack((raw&15,raw>>4),1).reshape(-1,8,8))
        palettes.append(np.frombuffer(r,'<u2',256,p-base))
        blocks.append(np.frombuffer(r,'<u2',count*8,m-base).reshape(-1,8))
    pal=np.concatenate((palettes[0][:112],palettes[1][112:])).astype(int)
    rgb=(((pal[:,None]>>[0,5,10])&31)*255//31).astype('u1')
    tile=np.concatenate(tiles)
    data=np.concatenate(blocks)
    y,x=np.indices((8,8))
    layers=0
    for i in range(2):
        a=data[:,4*i:4*i+4,None,None].astype(int)
        pix=tile[a&1023,y^((a>>11&1)*7),x^((a>>10&1)*7)]
        layers=np.where(pix==0,layers,pix+(a>>12)*16)
    atlas=layers.reshape(-1,2,2,8,8).transpose(0,1,3,2,4).reshape(-1,16,16)
    ids=np.frombuffer(r,'<u2',w*h,grid-base).reshape(h,w)&1023
    return rgb,ids,atlas[ids].transpose(0,2,1,3).reshape(h*16,w*16).astype('u1')
# Viridian (32,18) -> group 39, map 0. Check the return warp.
header=words(0x12c8b6c,1)[0]-base
layout,events=words(header,2)
warps=words(events-base+8,1)[0]-base
assert r[warps+5:warps+8]==bytes([1,1,37])
with open('source/tiles.h','w') as f:
 for name,addr in [('outside',19441612),('inside',layout-base)]:
  pal,ids,grid=render(addr)
  if name=='outside':grid=grid[240:320,496:576]
  print('static const unsigned char %s[%d][%d]={'%(name,*grid.shape),file=f)
  for row in grid:print('{'+','.join(map(str,row))+'},',file=f)
  print('};',file=f)
  print('static const unsigned int %sPal[]={'%name+','.join('0x%02x%02x%02x'%tuple(c) for c in pal)+'};',file=f)
