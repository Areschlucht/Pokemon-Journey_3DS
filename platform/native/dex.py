import struct,sys,os
r=open(sys.argv[1],'rb').read()
def ptr(j):return struct.unpack_from('<I',r,j)[0]-0x8000000
def spec(i):return 0xabb624+264*(i-1)
import numpy as np,json
from smol import unpack
exec(open('signs.py').read().split('rows=[]')[0])
def text(p):return ''.join(chars.get(n,'?') for n in r[p:p+24].split(b'\xff')[0])
keys=[]
for key,j in nodes.items():
 addr=ptr(j)
 if not 0<addr<len(r):continue
 w,h=struct.unpack_from('<II',r,addr)
 if 0<w<=150 and 0<h<=160 and w*h<=7500:keys.append(key)
names=['Bulbasaur','Charmander','Squirtle','Pikachu','Eevee','Chikorita','Cyndaquil','Totodile','Treecko','Torchic','Mudkip','Turtwig','Chimchar','Piplup','Snivy','Tepig','Oshawott','Chespin','Fennekin','Froakie','Rowlet','Litten','Popplio','Grookey','Scorbunny','Sobble','Sprigatito','Fuecoco','Quaxly']
lookup={}
for n in range(1,1550):lookup.setdefault(text(spec(n)+44),n)
starters=[lookup[s] for s in names if s in lookup]
print('starters',starters)
tables={};species=set(starters)
for k in range(0xd04368,0xd1297c,100):
 key=tuple(r[k:k+2])
 if key not in keys or key in tables:continue
 p=ptr(k+4)
 if not 0<p<len(r)-8 or not 1<=r[p]<=100:continue
 q=ptr(p+4)
 if not 0<q<len(r)-48:continue
 picks=[struct.unpack_from('<BBH',r,q+4*i) for i in range(12)]
 if any(not (0<lo<=hi<=100 and 0<n<1550) for lo,hi,n in picks):continue
 addr=ptr(nodes[key]);w,h=struct.unpack_from('<II',r,addr)
 t=np.frombuffer(r,'<u2',w*h,ptr(addr+12))&1023
 attrs=np.concatenate([np.frombuffer(r,'<u2',count,ptr(ptr(addr+off)+16)) for off,count in [(16,640),(20,384)]])
 mask=np.isin(attrs[t]&255,[2,3])
 if not mask.any():continue
 tables[key]=(r[p],picks,np.packbits(mask,bitorder='little').tobytes())
 species.update(n for l,h,n in picks)
print('maps',len(tables),'species',len(species))
species.update(json.load(open("trainers.json")))
stoneRules=[];evolutions={}
pending=list(species)
while pending:
 n=pending.pop()
 p=ptr(spec(n)+160)
 if not 0<p<len(r)-24:continue
 for k in range(20):
  method,item,target,extra,condition=struct.unpack_from('<HHHHI',r,p+12*k)
  if method==65535:break
  if method==3 and item in (211,212,213,214,216,217) and not extra and (not condition or (n,item,target)==(25,213,26)) and 0<target<1550:
   stoneRules.append((n,item,target))
   if target not in species:
    species.add(target);pending.append(target)
 method,level,target,extra,condition,end=struct.unpack_from('<HHHHIH',r,p)
 if method==1 and not extra and not condition and end==65535 and 1<=level<=100 and 0<target<1550:
  evolutions[n]=(level,target)
  if target not in species:
   species.add(target)
   pending.append(target)
moves={};learn=[];records={}
with open('romfs/dex.bin','wb') as out:
 for n in sorted(species):
  b=spec(n);name=text(b+44)
  try:
   pics=[]
   for pos in [88,92]:
    try:pics.append(unpack(r,ptr(b+pos))[:2048])
    except (IndexError,StopIteration):pics.append(None)
   pics=[pics[0] or pics[1],pics[1] or pics[0]]
   assert all(len(q)==2048 for q in pics)
   pal=np.frombuffer(r,'<u2',16,ptr(b+96)).astype(int)
   rgb=(((pal&31)<<11)|((pal&992)<<1)|(pal>>10)).astype('<u2')
   data=rgb.tobytes()+b''.join(pics)
  except Exception:print('skip',n,name);continue
  start=len(learn);j=ptr(b+148)
  for i in range(80):
   m,lv=struct.unpack_from('<HH',r,j+i*4)
   if not 0<m<1000 or lv>100:break
   v=0xb2148c+64*(m-33)
   if not 0<ptr(v)<len(r):continue
   info=struct.unpack_from('<H',r,v+10)[0]
   moves[m]=(text(ptr(v)),info&31,(info>>5)&3,info>>7,r[v+12]&127,r[v+14],r[v+13],(r[v+20]+8)%16-8)
   learn.append((lv,m))
  if len(learn)==start:continue
  records[n]=(name,*r[b:b+9],struct.unpack_from('<H',r,b+10)[0],start,len(learn)-start,out.tell())
  out.write(data)
for m in json.load(open("rivalmoves.json")):
 v=0xb2148c+64*(m-33)
 if not 0<ptr(v)<len(r):continue
 info=struct.unpack_from('<H',r,v+10)[0]
 moves[m]=(text(ptr(v)),info&31,(info>>5)&3,info>>7,r[v+12]&127,r[v+14],r[v+13],(r[v+20]+8)%16-8)
print(len(records),len(learn),len(moves),moves[33])
with open('dex.h','w') as f:
 def emit(s):print(s,file=f)
 emit('static const unsigned char makesContact[1000]={')
 for m in moves:emit('[%d]=%d,'%(m,r[0xb2148c+64*(m-33)+22]&1))
 emit('};')
 emit('static const unsigned short primaryAbility[1550]={')
 for n in records:emit('[%d]=%d,'%(n,struct.unpack_from('<H',r,spec(n)+24)[0]))
 emit('};')
 emit('static const int starters[]={'+','.join(map(str,starters))+'};')
 emit('static const struct Species{char name[26];int hp,atk,def,spd,spa,spdef,t1,t2,rate,xp,start,count,offset;} dex[1550]={')
 for n,row in records.items():emit('[%d]={'%n+','.join(map(json.dumps,row))+'},')
 emit('};\nstatic const struct Move{char name[32];int type,cat,power,accuracy,pp,target,priority;} moves[1000]={')
 for m,row in moves.items():emit('[%d]={'%m+','.join(map(json.dumps,row))+'},')
 emit('};\nstatic const struct Learn{unsigned short lv,m;} learn[]={'+','.join('{%d,%d}'%v for v in learn)+'};')
 emit('static const struct Encounter {int rate,offset;struct Pick{int lo,hi,n;} slots[12];} wild[436]={')
 grass=b''
 for key,(rate,picks,mask) in tables.items():
  if any(n not in records for l,h,n in picks):continue
  emit('[%d]={%d,%d,{'%(keys.index(key),rate,len(grass))+','.join('{%d,%d,%d}'%v for v in picks)+'}},')
  grass+=mask
 emit('};\nstatic const unsigned char grass[]={'+','.join(map(str,grass))+'};')

 emit('static const struct Growth{int curve,level,target;} growth[1550]={')
 count=0
 for n in records:
  lv,target=evolutions.get(n,(0,0))
  if target not in records:lv=target=0
  if target:count+=1
  emit('[%d]={%d,%d,%d},'%(n,r[spec(n)+21]&7,lv,target))
 emit('};')
 print(count,'simple level evolutions')

with open('stones.h','w') as f:
 print('static const struct StoneRule{int from,item,to;} stones[]={',file=f)
 for n,i,t in sorted(stoneRules):
  if n in records and t in records:print('{%d,%d,%d},'%(n,i,t),file=f)
 print('};',file=f)
