exec(open('export.py').read().split('def obj')[0])
import json,struct,sys
D=Path(sys.argv[2])
old={'Center','Mart','Window','Cottage','Pallet','Lab'}
rows=[]
from profiles import *
idx=-1
with open('/dev/shm/district.bin','wb') as out,open(D/'districts.h','w') as f:
 def emit(s): print(s,file=f)
 emit('static const struct LayoutEntry extensions[]={')
 for n in (199,303,201):
  p,t,g=render(layout[n]);h,w=g.shape
  emit('{0x%x,%d,"%s"},'%(base+layout[n],out.tell(),names.get(n,'').split(' ·')[0]))
  out.write(struct.pack('<III',base+layout[n],w,h)+p.tobytes()+g.tobytes()+bytes([128])*g.size+g.tobytes())
 emit('};')
 emit('static const struct District {unsigned id;int x,y,w,h,top,eave,end,mode;} districts[]={')
 for n in sorted(groups):
  for x,y,w,h,*tag in groups[n]:
   typ,top,e,end=profile(n,x,y,w,h,tag)
   if typ in old:continue
   W,H=words(layout[n],2)
   assert x+w<=W and y+h<=H
   mode=['Terrace','Museum','Tower','Island','Hall','Amber','Island hall'].index(typ)+1 if typ!='House' else 0
   idx+=1
   if idx in skip:continue
   if idx in rules:
    top,e,end,mode=rules[idx];top,e,end=[round(k*h*.16) for k in (top,e,end)]
   rows.append([names.get(n,str(n)),typ,n,x,y,w,h])
   emit('{0x%x,%d,%d,%d,%d,%d,%d,%d,%d},'%(base+layout[n],x*16,y*16,w*16,h*16,top,e,end,mode))
 emit('};')
print(len(rows));json.dump(rows,open('/dev/shm/rows.json','w'))
