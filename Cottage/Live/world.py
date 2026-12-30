from height import relief
from towns import towns
exec(open('art.py').read())
with open('field.bin','wb') as out:
 for addr,slot,models in [(0x128a7cc,1,[(31,6,4),(31,15,5),(30,23,5)]),(0x1218a3c,0,[(24,8,5),(24,15,5)]),(0x12b8ff0,38,[(19,6,5)]),(0x1275504,0,[])]:
  pal,ids,grid=render(addr)
  h,w=grid.shape
  data=relief(ids,grid,towns.get(slot,(0,[]))[1],slot)
  z=np.frombuffer(data[:h*w],dtype='u1').reshape(h,w).copy()
  surface=np.frombuffer(data[h*w:],dtype='u1').reshape(h,w).copy()
  for x,y,width in models:
   x*=16;y*=16;width*=16
   for j in range(8,80):
    if y+j>=h:break
    z[y+j,x:x+width]=64 if j<74 else 128
    surface[y+j,x:x+width]=grid[y+76 if y+76<h else y+73,x:x+width]
  out.write(struct.pack('<III',addr+base,w,h)+pal.tobytes()+grid.tobytes()+z.tobytes()+surface.tobytes())
