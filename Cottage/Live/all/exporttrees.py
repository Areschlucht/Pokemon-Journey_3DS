from pathlib import Path
import numpy as np,sys,zipfile,io
src=Path(sys.argv[1])
art=(src/'forest.h').read_text().splitlines()
z=(src/'volume.h').read_text().splitlines()
def row(s,w):
 return np.array(list(map(int,s.split('={')[-1].strip('{},;').split(',')))).reshape(-1,w)
with zipfile.ZipFile('/workspace/TreeModels.zip','w',8) as out:
 for k,(i,name) in enumerate([(1,'Autumn'),(2,'Pine'),(4,'Safari')]):
  w=48 if k==2 else 32
  a=row(art[i],w);d=row(z[k+1],w)
  colors=[[255,164,65],[238,123,41],[180,82,8],[123,57,0],[115,98,98],[65,57,49],[123,74,32],[197,180,90]] if k!=2 else [[180,238,82],[139,213,82],[90,164,49],[57,90,90],[74,123,74],[90,98,49],[139,131,49],[65,57,49],[57,139,98],[123,197,49]]
  p=io.StringIO();p.write('mtllib '+name+'.mtl\n')
  out.writestr(name+'.mtl',''.join('newmtl m%d\nKd %.4f %.4f %.4f\n'%(j+1,*(v/255 for v in c)) for j,c in enumerate(colors)))
  n=1
  for y,x in zip(*np.where(a)):
   col=a[y,x]&15
   assert 1<=col<=len(colors)
   front=d[y,x]-32
   back=-max(2,abs(front))-1
   X=x-w//2;Y=len(a)-1-y
   for Z in (back,front):
    for u,v in [(0,0),(1,0),(1,1),(0,1)]:p.write('v %d %d %d\n'%(X+u,Y+v,Z))
   p.write('usemtl m%d\n'%col)
   for face in [(3,2,1,0),(4,5,6,7),(0,1,5,4),(1,2,6,5),(2,3,7,6),(3,0,4,7)]:p.write('f '+' '.join(str(n+j) for j in face)+'\n')
   n+=8
  out.writestr(name+'.obj',p.getvalue())
