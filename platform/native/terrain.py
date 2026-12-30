"""Generate verified ledge positions from Journey 1.0.3. Run after generating routes.h."""
import struct,sys
import numpy as np
rom=open(sys.argv[1],'rb').read()
def ptr(at):
 return struct.unpack_from('<I',rom,at)[0]-0x8000000
# Behavior alone is also set on water edges, doors and moving floors.
# Only allow terrain metatiles visually checked against routes.bin.
ledges={
 0x38:(2,{132,134,140,874,882,890}),
 0x39:(3,{131,133,875,883,891}),
 0x3b:(1,{135,143,151,176,177,184,185,192,193,200,201,570,571,640,654,655,661,700,705,755,756,764})
}
offsets=[0];entries=[]
for line in open('routes.h').readlines()[2:]:
 if not line.startswith('{0x'):break
 p,w,h=line[1:].split(',')[:3]
 addr=int(p,16)-0x8000000
 w,h=int(w),int(h)
 assert struct.unpack_from('<II',rom,addr)==(w,h)
 raw=np.frombuffer(rom,'<u2',w*h,ptr(addr+12))
 attrs=np.concatenate([np.frombuffer(rom,'<u2',count,ptr(ptr(addr+off)+16)) for off,count in [(16,640),(20,384)]])
 for ix in np.flatnonzero(raw&3072):
  ix=int(ix);tile=int(raw[ix])&1023
  entry=ledges.get(int(attrs[tile])&255)
  if not entry or tile not in entry[1]:continue
  direction=entry[0]
  if direction==1:
   if not 0<ix//w<h-1:continue
   delta=w
  else:
   if not 0<ix%w<w-1:continue
   delta=1
  if (raw[ix-delta]|raw[ix+delta])&3072:continue
  entries.append(ix*4+direction)
 offsets.append(len(entries))
assert len(offsets)==437 and len(entries)<65536
with open('terrain.h','w') as f:
 for name,values in [('ledgeStart',offsets),('ledgeTiles',entries)]:
  print('static const unsigned short '+name+'[]={',file=f)
  for i in range(0,len(values),16):print(','.join(map(str,values[i:i+16]))+',',file=f)
  print('};',file=f)
print(len(entries),'ledges in',sum(a!=b for a,b in zip(offsets,offsets[1:])),'map records')
