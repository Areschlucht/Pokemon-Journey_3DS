from pathlib import Path
import struct,zipfile
from PIL import Image
a=Path('/dev/shm/sun.bin').read_bytes();b=Path('/dev/shm/tree.bin').read_bytes()
assert len(a)==len(b)
i=0;n=0
while i<len(a):
 addr,w,h=struct.unpack_from('<III',a,i)
 assert a[i:i+780+w*h]==b[i:i+780+w*h]
 n+=1;i+=780+3*w*h
print(n,len(b))
im=Image.new('RGB',(960,320))
for j in range(2):
 f=Path('/dev/shm/tree0_'+str(j+1)+'.rgb')
 im.paste(Image.frombytes('RGB',(240,160),f.read_bytes(),'raw','BGR;16',512).resize((480,320),Image.Resampling.NEAREST),(480*j,0))
im.save('/workspace/ViridianTrees.png')
with zipfile.ZipFile('/workspace/JourneyTrees.zip','w',8) as z:
 z.writestr('3ds/JourneyPlay/field.bin',b)
 z.writestr('README.txt','Optional tree test for JourneyStores. Back up field.bin and replace it with this file. Includes the sunlight test. Restore the previous file to revert. Uses upright pixel art with per-column heights for the supported tree tiles. Does not change the ROM, settings, or saves. Hardware performance unverified. To rebuild use python3 canopy.py Journey.gba original-field.bin services.h sun.bin then python3 trees.py Journey.gba sun.bin field.bin.')
 for f in ('trees.py','canopy.py','grounding.py','services.h'):z.write(f,'source/'+f)
