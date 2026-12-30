# Decode the region map section via the header, even for shared layouts.
import json
exec(open('signs.py').read().split('rows=[]')[0])
from pathlib import Path
src=Path('routes.h')
lines=src.read_text().splitlines(True)
i=2
for key,j in nodes.items():
 addr=ptr(j)
 if not 0<addr<len(r)-8:continue
 w,h=struct.unpack_from('<II',r,addr)
 if not 0<w<=150 or not 0<h<=160 or w*h>7500:continue
 assert int(lines[i].split(',')[0][1:],16)==addr+0x8000000
 p=ptr(0xeebe84+8*(r[j+20]-88))
 name=''.join(chars[n] for n in r[p:p+32].split(b'\xff')[0]).replace('é','e')
 if key== (38,3): name="Oak's Lab"
 if name and '"Journey"' in lines[i]:lines[i]=lines[i].replace('"Journey"',json.dumps(name))
 i+=1
assert i==438
src.write_text(''.join(lines))
