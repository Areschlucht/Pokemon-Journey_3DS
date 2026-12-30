from smol import unpack
from height import relief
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
out=open('journey.bin','wb')
out.write(b'JAT2')
from towns import towns
layouts=[19441612, 19443180, 19447216, 19451828, 19457780, 19465628, 19468020, 19473576, 19480872, 19484748, 19486144, 19490980, 19494376, 19498732, 19505024, 19509596, 19510752, 19516228, 19524064, 19530940, 19536736, 19543612, 19550304, 19554036, 19560216, 19577372, 19579808, 19582724, 19588760, 19593596, 19596544, 19604260, 19605616, 19613492, 19614488, 19623016, 19627252, 19632112, 19670344, 19675180, 19679216]+[0x125bd6c,0x125c510,0x125ccb4,0x125dbd8,0x125dfbc,0x125e964,0x125e3a0,0x121f480]
labels=open('source/locations.h','w')
print('static const char *locations[49]={',file=labels)
for slot,off in enumerate(layouts,1):
    section,buildings=towns.get(slot,(None,[]))
    name='AREA %02d'%slot
    if section:
        address=words(0xeebe84+8*(section-88),1)[0]-base
        name=''.join(chr(c-122 if c<213 else c-116) if 187<=c<=238 else ' ' for c in r[address:address+25].split(b'\xff')[0]).upper()
    print('    "'+name+'",',file=labels)
    result=render(off)
    if result is None:continue
    rgb,ids,img=result
    if slot==1:Image.fromarray(rgb[img]).save('preview.png')
    out.write(struct.pack('<II',*img.shape[::-1])+rgb.tobytes()+img.tobytes()+relief(ids,img,buildings,slot))
    print(slot,name,hex(off),len(buildings))
print('};',file=labels)
labels.close()
out.close()
