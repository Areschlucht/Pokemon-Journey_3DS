import os,sys,struct,json,textwrap
r=open(sys.argv[1],'rb').read()
def ptr(i):return struct.unpack_from('<I',r,i)[0]-0x8000000
root=0x12c8e30
nodes={}
for group in range(34,76):
 lo=ptr(root+group*4);hi=ptr(root+group*4+4) if group<75 else root
 for m,h in enumerate(range(lo,hi,4)):
  j=ptr(h)
  if j>0 and j<len(r):nodes[group,m]=j
nodes[37,42]=nodes.pop((37,42))
nodes[37,35]=nodes.pop((37,35))
chars={0:' ',0x1b:'é',0xad:'.',0xae:'-',0xab:'!',0xac:'?',0xb8:',',0xb4:"'",0xb1:'"',0xb2:'"',0xb3:"'",0xb0:'...',0xf0:':',0xba:'/',0xfe:' ',0xfa:' ',0xfb:'\n',0x79:'^',0x7a:'v',0x7b:'<',0x7c:'>'}
for i,s in [(0xbb,'ABCDEFGHIJKLMNOPQRSTUVWXYZ'),(0xd5,'abcdefghijklmnopqrstuvwxyz'),(0xa1,'0123456789')]:
 chars.update({i+k:c for k,c in enumerate(s)})
rows=[];pages=[];index=0
for key,j in nodes.items():
 addr=ptr(j)
 if not 0<addr<len(r):continue
 w,h=struct.unpack_from('<II',r,addr)
 if not (0<w<=150 and 0<h<=160 and w*h<=7500):continue
 assert int(open('routes.h').readlines()[index+2].split(',')[0][1:],16)==addr+0x8000000
 e=ptr(j+4)
 if e>0:
  for i in range(r[e+3]):
   a=ptr(e+16)+12*i;t=ptr(a+8)
   if t<=0 or r[t:t+2]!=b'\x0f\x00' or r[t+6:t+9]!=b'\x09\x03\x02':continue
   p=ptr(t+2);end=r.find(b'\xff',p,p+1500)
   if p<0 or end<=p:continue
   try:s=''.join(chars[c] for c in r[p:end])
   except KeyError:continue
   first=len(pages)
   for section in s.split('\n'):
    lines=textwrap.wrap(' '.join(section.split()),26)
    for k in range(0,len(lines),2):pages.append((lines[k],lines[k+1] if k+1<len(lines) else ''))
   if first<len(pages):rows.append((index,*struct.unpack_from('<hh',r,a),first,len(pages)))
 index+=1
print(index,len(rows),len(pages))
with open('signs.h','w') as f:
 print('static const struct Sign {int area,x,y,start,end;} signs[]={',file=f)
 for row in rows:print('{%d,%d,%d,%d,%d},'%row,file=f)
 print('};\nstatic const char*pages[][2]={',file=f)
 for pair in pages:print('{'+','.join(json.dumps(a,ensure_ascii=False) for a in pair)+'},',file=f)
 print('};',file=f)
