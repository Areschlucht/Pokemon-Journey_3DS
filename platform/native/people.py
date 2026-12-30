leaders=[]
exec(open("leaders.py").read().split("bossText={}")[0])
candidates=[]
exec(open('signs.py').read().split("print(index,len(rows)")[0])
from collections import Counter
import numpy as np
palettes={struct.unpack_from('<H',r,j+4)[0]:ptr(j) for j in range(0xcdf438,0xcdf630,8)}
loot=[];art={};actors=[];stats=Counter()
def sprite(g):
 if g in art:return art[g]
 a=ptr(0xe1ea58+4*g)
 if a<0 or a+36>len(r) or r[a:a+2]!=b'\xff\xff':return
 tag=struct.unpack_from('<H',r,a+2)[0]
 w,h=struct.unpack_from('<HH',r,a+8)
 if tag not in palettes or (w!=16 and g!=280) or h not in (16,32):return
 p=ptr(a+28)
 if p<0 or p+24>len(r):return
 rgb=np.frombuffer(r,'<u2',16,palettes[tag]).astype(int)
 rgb=(((rgb&31)<<11)|((rgb&992)<<1)|(rgb>>10)).astype('<u2')
 rgb[0]=0
 frames=[]
 for n in range(3):
  b=ptr(p+n*8)
  if b<0 or b+w*h//2>len(r) or struct.unpack_from('<H',r,p+n*8+4)[0]!=w*h//2:break
  q=np.frombuffer(r,'u1',w*h//2,b)
  ids=np.stack((q&15,q>>4),1).reshape(h//8,w//8,8,8).transpose(0,2,1,3).reshape(h,w)
  frame=np.zeros((32,16),'<u2');frame[32-h:]=rgb[ids[:,(w-16)//2:(w+16)//2]];frames.append(frame)
 if not frames:return
 if len(frames)!=3:frames=[frames[0]]*3
 art[g]=len(art);pics.write(np.array(frames,dtype='<u2').tobytes());return art[g]
pics=open('romfs/people.bin','wb')
index=0
for key,j in nodes.items():
 addr=ptr(j)
 if not 0<addr<len(r):continue
 w,h=struct.unpack_from('<II',r,addr)
 if not (0<w<=150 and 0<h<=160 and w*h<=7500):continue
 e=ptr(j+4)
 if e>0:
  for i in range(r[e]):
   a=ptr(e+4)+i*24;t=ptr(a+16)
   if t<=0 or t+12>len(r):continue
   g=r[a+1]+256*(r[a+2]&3)
   x,y=struct.unpack_from('<hh',r,a+4)
   if not (0<=x<w and 0<=y<h):continue
   if g==0x3b and r[t:t+3]==bytes([26,0,128]) and r[t+5:t+8]==bytes([26,1,128]) and r[t+10:t+13]==bytes([9,1,2]):
    item,qty=struct.unpack_from('<H',r,t+3)[0],struct.unpack_from('<H',r,t+8)[0]
    if 0<item<2000 and 0<qty<100:
     pos=0xaaf870+48*item;off=ptr(pos)
     if 0<off<len(r):
      txt=r[off:off+32].split(b'\xff')[0]
      title=''.join(chars.get(n,'?') for n in txt)
      if title and len(title)<=24:loot.append((index,x,y,item,qty,title))
   if t in bosses:leaders.append((index,a,t,g,x,y))
   if r[t:t+3] in (bytes([92,36,0]),bytes([92,37,0])) and not any(r[a+20:a+22]):candidates.append((index,a,t,g,x,y))
   if r[a+20:a+22]!=b'\0\0':continue
   if r[t:t+2]==b'\x6a\x5a':t+=2
   stats[r[t:t+2].hex()]+=1
   if r[t:t+2]!=b'\x0f\x00' or r[t+6:t+8] not in [b'\x09\x02',b'\x09\x04',b'\x09\x03']:continue
   if r[t+8] not in (2,108):continue
   p=ptr(t+2);end=r.find(b'\xff',p,p+1600)
   if p<0 or end<=p:continue
   try:s=''.join(chars[c] for c in r[p:end])
   except KeyError:continue
   pic=sprite(g)
   if pic is None:continue
   first=len(pages)
   for section in s.split('\n'):
    lines=textwrap.wrap(' '.join(section.split()),26)
    for k in range(0,len(lines),2):pages.append((lines[k],lines[k+1] if k+1<len(lines) else ''))
   if first<len(pages):actors.append((index,x,y,first,len(pages),pic,{7:0,8:1,9:3,10:2}.get(r[a+9],1)))
 index+=1
exec(open("trainers.py").read())
ball=sprite(0x3b)
pics.close()
print('items',len(loot),ball,loot[:3],[l for l in loot if l[0]==189])
with open("loot.h","w") as f:
 print("#define BALL_FRAME",ball,file=f)
 print("static const struct Pickup {int area,x,y,id,qty;const char*name;} loot[]={",file=f)
 for area,x,y,item,qty,name in loot:print('{%d,%d,%d,%d,%d,%s},'%(area,x,y,item,qty,json.dumps(name,ensure_ascii=False)),file=f)
 print("};",file=f)
print(len(actors),len(art),len(pages),stats.most_common(5))
print([x for x in actors if x[0]==189])
with open('signs.h','w') as f:
 print('static const struct Sign {int area,x,y,start,end;} signs[]={',file=f)
 for row in rows:print('{%d,%d,%d,%d,%d},'%row,file=f)
 print('};\nstatic const char*pages[][2]={',file=f)
 for pair in pages:print('{'+','.join(json.dumps(a,ensure_ascii=False) for a in pair)+'},',file=f)
 print('};\n#define PIC_COUNT',len(art),file=f)
 print('static const struct Person {struct Sign text;int pic,face;} people[]={',file=f)
 for row in actors:print('{{%d,%d,%d,%d,%d},%d,%d},'%row,file=f)
 print('};',file=f)
