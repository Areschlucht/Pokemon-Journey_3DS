import json,base64,io
from PIL import Image,ImageDraw
cards=json.load(open('/tmp/cards'))[:139]
out=Image.new('RGB',(1100,14*89));d=ImageDraw.Draw(out)
for j,c in enumerate(cards):
 im=Image.open(io.BytesIO(base64.b64decode(c[3].split(',')[1])));im.thumbnail((108,72));x=j%10*110;y=j//10*89;out.paste(im,(x,y));d.text((x,y+72),str(j+1))
out.save('/tmp/orig.png')
