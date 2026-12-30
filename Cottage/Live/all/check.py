exec(open('index.py').read())
from sites import *
register(layout)
from PIL import ImageDraw
out=Image.new('RGB',(960,((sum(map(len,groups.values()))+11)//12)*78));d=ImageDraw.Draw(out)
j=0;bad=[]
for n in sorted(groups):
 p,t,g=render(layout[n])
 for x,y,w,h,*tag in groups[n]:
  im=Image.fromarray(p[g[16*y:16*(y+h),16*x:16*(x+w)]])
  if im.size!=(16*w,16*h):bad.append((n,x,y,w,h))
  im.thumbnail((79,61));a=j%12*80;b=j//12*78;out.paste(im,(a,b));d.text((a,b+61),f'{n}/{x}/{y}');j+=1
out.save('/tmp/list.jpg',quality=93)
print(j,bad)
