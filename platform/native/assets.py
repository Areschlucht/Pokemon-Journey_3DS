import struct,re,pathlib,sys
rom=pathlib.Path(sys.argv[1]).read_bytes()
header=open('../services.h').read()
with open(sys.argv[2],'rb') as src,open('romfs/field.bin','wb') as out,open('romfs/tiles.bin','wb') as tiles:
 for addr in [0x928a7cc,0x9275504]:
  key=hex(addr)
  off=int(re.search(key+r',(\d+),"',header)[1])
  header=header.replace(key+','+str(off)+',"',key+','+str(out.tell())+',"')
  src.seek(off)
  id,w,h=struct.unpack('<III',src.read(12))
  assert addr==id
  out.write(struct.pack('<III',id,w,h)+src.read(768+3*w*h))
  W,H,_,ptr=struct.unpack_from('<IIII',rom,addr-0x8000000)
  assert (W*16,H*16)==(w,h)
  print(W,H)
  for y in range(H):
   row=[struct.unpack_from('<H',rom,ptr-0x8000000+2*(y*W+x))[0]>>10 for x in range(W)]
   tiles.write(bytes(row))
   if H<20 or 17<=y<=22:print(y,''.join('#' if r&3 else '.' if r==12 else str(r//4) for r in row))
open('services.h','w').write(header)
