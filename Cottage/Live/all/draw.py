import numpy as np,ctypes as ct,math
from PIL import Image
from models import model
lib=ct.CDLL('./render.so')
def view(im,q,angle=0,pitch=.59):
 data=np.array([sum([list(x) for x in row[:4]],[])+(row[4]+[-1] if type(row[4])==list else [0,0,1,1,int(row[4][1:],16)])+[row[5]] for row in q],'f')
 pts=data[:,:12].reshape(-1,3)
 w,h=im.size
 a,b=pts.min(0),pts.max(0);c=(a+b)*.5
 W=int(w+max(c[1],10)*1.3+18);H=int(b[2]+(b[1]-a[1])*.8+16)
 dst=np.zeros((H,W,4),'u1');src=np.asarray(im.convert('RGB')).copy()
 ptr=lambda a:ct.c_void_p(a.ctypes.data)
 lib.render3d(ptr(dst),W,H,ptr(src),w,h,ptr(data),len(data),*[ct.c_float(x) for x in [angle,pitch,c[1],c[2],1]])
 pic=Image.fromarray(dst);return pic.crop(pic.getbbox())
if __name__=='__main__':
 for i,name in enumerate(['Center','Mart']):
  im=Image.open('/tmp/'+('case0' if not i else 'base1')+'.png')
  for j,ang in enumerate([-.4,0,.4]):view(im,model(*im.size,name),ang).save('/tmp/r%d%d.png'%(i,j))
