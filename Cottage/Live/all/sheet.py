exec(open('index.py').read())
from PIL import ImageDraw
lst=[(n,i) for n,i in enumerate(layout) if rooms.get(i) in (1,3,6,None) and i not in layout[:n] and a[i//4+4]>base]
for k in range(0,len(lst),42):
 out=Image.new('RGB',(960,7*128));d=ImageDraw.Draw(out)
 for j,(n,i) in enumerate(lst[k:k+42]):
  try:pal,ids,grid=render(i)
  except Exception:print(n);continue
  im=Image.fromarray(pal[grid]);im.thumbnail((158,110));x=j%6*160;y=j//6*128;out.paste(im,(x,y));d.text((x,y+110),str(n)+' '+str(ids.shape[::-1]))
 out.save('/tmp/s%d.jpg'%k,quality=91)
print(len(lst))
