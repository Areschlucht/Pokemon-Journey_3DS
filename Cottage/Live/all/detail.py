exec(open('index.py').read())
from PIL import ImageDraw
for j,items in enumerate([[(354,6,6,48,38),(49,5,8,36,30),(353,30,22,25,11)],[(51,0,9,13,16),(51,0,42,13,14),(59,0,23,24,21),(365,6,33,24,21),(53,44,4,22,14),(109,36,9,14,12),(110,34,2,14,12),(111,15,12,12,12),(65,19,1,11,15),(61,9,12,12,12),(367,10,14,12,12),(43,13,0,11,9)]]):
 out=Image.new('RGB',(1100,900));X=20;Y=20;M=0
 for n,x,y,w,h in items:
  p,ids,g=render(layout[n]);s=11 if j==0 else 12;im=Image.fromarray(p[g[y*16:(y+h)*16,x*16:(x+w)*16]]).resize((w*s,h*s));d=ImageDraw.Draw(im,'RGBA')
  if X+w*s>1100:X=20;Y+=M+40;M=0
  M=max(M,h*s)
  for a in range(w):d.line((a*s,0,a*s,h*s),fill=(255,0,50,100))
  for b in range(h):d.line((0,b*s,w*s,b*s),fill=(255,0,50,100))
  out.paste(im,(X,Y));d=ImageDraw.Draw(out)
  for a in range(0,w,2):d.text((X+a*s,Y-14),str(a+x))
  for b in range(0,h,2):d.text((X-16,Y+b*s),str(b+y))
  d.text((X,Y+h*s),str(n),'yellow');X+=w*s+24
 out.crop(out.getbbox()).save('/tmp/d%d.png'%j)
