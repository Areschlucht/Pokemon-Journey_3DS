from PIL import Image,ImageDraw,ImageFont
out=Image.new('RGB',(1000,1060),'#161c29')
d=ImageDraw.Draw(out)
font=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',18)
for i,t in enumerate(('Current build','Lighting test')):
 d.text((14+496*i,13),t,font=font,fill=['#eeeef6','#91e0bd'][i])
 for j,k in enumerate([0,32,33]):
  f=('/dev/shm/shade' if i else '/tmp/teststore')+str(k)+'_1.rgb'
  im=Image.frombytes('RGB',(240,160),open(f,'rb').read(),'raw','BGR;16',512)
  out.paste(im.resize((480,320),Image.Resampling.NEAREST),(12+i*496,48+j*334))
out.save('/workspace/Lighting.png')
