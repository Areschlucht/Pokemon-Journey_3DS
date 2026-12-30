exec(open('index.py').read())
from PIL import ImageDraw
for seq in [list(range(39,50)),[51,53,54,55,56,59,61,64,65,68,70,72,74,108,109,110,111,191,192,193,194,195,196,199,201,302,303],[349,350,351,352,353,354,355,356],[357,359,360,361,362,365,367,370,373,374,377,378,380,404,414]]:
 for k in range(0,len(seq),8):
  out=Image.new('RGB',(960,1160))
  for j,n in enumerate(seq[k:k+8]):
   pal,ids,g=render(layout[n]);h,w=ids.shape;s=min(460//w,258//h,10)
   im=Image.fromarray(pal[g]).resize((s*w,s*h));d=ImageDraw.Draw(im,'RGBA')
   for x in range(0,w,5):
    d.line((x*s,0,x*s,s*h),fill=(255,0,120,125))
    for y in range(0,h,5):
     if x==0:d.line((0,y*s,s*w,y*s),fill=(255,0,120,125))
   X=j%2*480+17;Y=j//2*290+16;out.paste(im,(X,Y));d=ImageDraw.Draw(out)
   for x in range(0,w,5):d.text((X+x*s,Y-14),str(x))
   for y in range(0,h,5):d.text((X-16,Y+y*s),str(y))
   d.text((X+394,Y-14),'#'+str(n),'yellow')
  out.save('/tmp/g%d.png'%seq[k])
