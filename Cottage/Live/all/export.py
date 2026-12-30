exec(open('index.py').read())
from sites import *
from draw import view,model
import base64,io,zipfile,hashlib,os
from pathlib import Path
register(layout)
from regions import regions
names.update(regions(a,r,layout,base))
def png(im):
 b=io.BytesIO();im.save(b,'PNG');return b.getvalue()
def uri(im):return 'data:image/png;base64,'+base64.b64encode(png(im)).decode()
def profile(n,x,y,w,h,kind):
 if (n,x,y)==(344,31,6):return ("Window",0,0,0)
 if kind:return (kind[0],0,0,0)
 if (n,x,y) in [(344,31,6),(344,31,15),(344,30,23),(40,24,8),(40,24,15),(401,19,6)]:return ('Cottage',9,46,72)
 if n in [347,39]:return ('Pallet',8,44,80) if w==5 else ('Lab',8,49,80)
 if n in [190,191,192,193,194,195,196,199] and w==5 and h==4:return ('Island',9,42,64)
 if n==190 and w==7:return ('Island hall',11,69,96)
 if n in [49,167,354] and h>=14:return ('Tower',6,80,h*16)
 if n in [49,167,354] and h>=6:return ('Terrace',1,32,h*16)
 if n in [353,45] and w==4:return ('Terrace',4,35,h*16)
 if n in [41,349] and w==11:return ('Museum',6,60,106)
 if w in [6,7] and h==5:return ('Hall',1,46,80)
 if n in [414] and w==5:return ('Amber',6,43,64)
 if h==4:return ('House',6,41,64)
 return ('House',6,min(h*16-15,round(h*16*.57)),h*16)
def obj(q,im):
 w,h=im.size
 out=['mtllib building.mtl','o Exterior'];mats=[];colors={}
 for i,row in enumerate(q):
  for x,y,z in row[:4]:out.append('v %g %g %g'%((x-w/2)/16,z/16,-y/16))
  t,light=row[-2:]
  if isinstance(t,str):u=v=0;du=dv=1;rgb=tuple(bytes.fromhex(t[1:]))
  else:
   u,v,du,dv=t;rgb=(255,255,255)
   assert u>=0 and v>=0 and u+du<=w and v+dv<=h,(t,w,h)
  for a,b in [(u,v),(u+du,v),(u+du,v+dv),(u,v+dv)]:out.append('vt %.7f %.7f'%(a/w,1-b/h))
  key=(rgb,light,type(t)==list)
  if key not in colors:
   id='surface%d'%len(colors);colors[key]=id
   mats.extend(['newmtl '+id,'Kd '+' '.join(str(c*light/255) for c in rgb),'illum 1'])
   if key[-1]:mats.append('map_Kd texture.png')
  out.append('usemtl '+colors[key])
  for f in [(1,3,2),(1,4,3)]:
   # Orient faces toward the outside. Texture coordinates follow vertex order.
   pts=np.array(row[:4]);N=np.cross(pts[f[1]-1]-pts[f[0]-1],pts[f[2]-1]-pts[f[0]-1])
   if not N.any():continue
   if N[2]<0 or (N[2]==0 and (N[1]>0 or N[0] and N[0]*(pts[0,0]-w/2)<0)):f=f[::-1]
   out.append('f '+' '.join('%d/%d'%(4*i+k,4*i+k) for k in f))
 return '\n'.join(out)+'\n','\n'.join(mats)+'\n'
records=[];assets={};source={}
def store(s):
 id=hashlib.sha256(s).hexdigest()[:12];return id
z=zipfile.ZipFile('JourneyBuildings.zip','w',8)
for n in sorted(groups):
 p,t,g=render(layout[n])
 for x,y,w,h,*tag in groups[n]:
  name=names.get(n,'Layout '+str(n))
  style,top,eave,end=profile(n,x,y,w,h,tag)
  im=Image.fromarray(p[g[16*y:16*(y+h),16*x:16*(x+w)]])
  if style=='Center' and h==4:
   baseim=Image.fromarray(render(layout[344])[0][render(layout[344])[2][512:592,448:528]])
   baseim.paste(im,(0,16));im=baseim
  key=store(png(im)+style.encode())
  if key not in assets:
   q=model(*im.size,style,top,eave,end)
   mesh,mtl=obj(q,im)
   for file,data in [('building.obj',mesh),('building.mtl',mtl),('texture.png',png(im))]:z.writestr('models/'+key+'/'+file,data)
   assets[key]=[uri(im)]+[uri(view(im,q,a)) for a in [0,-.52,.52]]
   if tag:source[style]=q
  records.append([style,name,n,x,y,key,hex(layout[n]+base)])
records.sort(key=lambda c:(0 if c[0]=='Center' else 1 if c[0]=='Mart' else 2,c[1],c[2],c[3],c[4]))
print(len(records),len(assets),Counter(a[0] for a in records))
z.writestr('locations.csv','type,area,layout,x,y,model,mapPointer\n'+'\n'.join(','.join(map(str,row)) for row in records))
z.writestr('README.txt','One map tile = 1 unit. Y is up. Keep each OBJ with its MTL and PNG. Use nearest-neighbor filtering and double-sided materials. Centers and Marts are the first review batch. Others are draft proxies, including some partial and alternate layouts. Layout 195 borrows the clipped top strip from Viridian. No game code or saves included.')
z.close()
json.dump([records,assets],open('data.json','w'))
json.dump(source,open('mesh.json','w'))
