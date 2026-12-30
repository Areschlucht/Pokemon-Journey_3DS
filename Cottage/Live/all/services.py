exec(open('index.py').read())
from functools import lru_cache
unpack=lru_cache(None)(unpack)
def crop(n,x,y,w,h):
 p,ids,g=render(layout[n]);return p[g[y*16:(y+h)*16,x*16:(x+w)*16]]
refs=[crop(344,28,33,5,4),crop(344,38,24,4,4)]
for j,im in enumerate(refs+[crop(190,11,0,7,6),crop(191,19,4,5,4),crop(414,31,21,4,4)]):Image.fromarray(im).save('/tmp/base%d.png'%j)
hits=[]
for n,i in enumerate(layout):
 if i in layout[:n] or a[i//4+4]<base:continue
 try:p,ids,g=render(i)
 except Exception:print('skip',n);continue
 for j,im in enumerate(refs):
  w=im.shape[1]//16
  if ids.shape[0]<4 or ids.shape[1]<w:continue
  t=p[g[::4,::4]].astype('i2')
  score=0
  for x,y in [(4,2),(7,5),(3,6),(8,9),(9,14),(6,3),(10,5),(6,12)]:
   score=score+abs(t[y::4,x::4][:ids.shape[0]-3,:ids.shape[1]-w+1]-im[4*y,4*x]).sum(axis=2)
  for y,x in zip(*np.where(score<360)):
   pic=p[g[y*16:y*16+64,x*16:x*16+16*w]]
   delta=np.abs(pic.astype(float)-im).mean()
   if delta<24:
    hits.append([n,int(x),int(y),j]);print(n,x,y,j,round(delta,2))
import json
json.dump(hits,open('matches.json','w'))
