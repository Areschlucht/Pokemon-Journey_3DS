from PIL import Image,ImageDraw,ImageFont
f=ImageFont.truetype('DejaVuSansMono-Bold.ttf',13)
with open('source/font.h','w') as o:
 print('static const unsigned char font[224][16]={',file=o)
 for c in range(32,256):
  im=Image.new('1',(8,16))
  ImageDraw.Draw(im).text((0,0),chr(c) if c<127 or c>=161 else " ",font=f,fill=1)
  print('{'+','.join(map(str,im.tobytes()))+'},',file=o)
 print('};',file=o)
