# Units are pixels in Journey's source tiles. +y is toward the back.
def model(w,h,style,top=0,eave=0,end=0):
 q=[]
 def quad(a,b,c,d,tex,l=1):
  q.append([a,b,c,d,tex,l])
 def wall(x,y,z,W,H,tex,l=1):
  quad((x,y,z+H),(x+W,y,z+H),(x+W,y,z),(x,y,z),tex,l)
 def slope(x,y,z,W,Y,Z,tex,l=1):
  quad((x,Y,Z),(x+W,Y,Z),(x+W,y,z),(x,y,z),tex,l)
 def block(x,y,z,W,D,H,front,cap,side=None):
  wall(x,y,z,W,H,front)
  slope(x,y,z+H,W,y+D,z+H,cap)
  wall(x,y+D,z,W,H,side or cap,.6)
  for a in [x,x+W]:
   quad((a,y+D,z+H),(a,y,z+H),(a,y,z),(a,y+D,z),side or cap,.74)
 def ribs(x,y,z,W,D,H):
  for a in [x,x+W-2]:block(a,y,z,2,D,H,'#70809b','#a5b8d0')
 if style=='Window':
  # Four-cell northern Viridian cottage. Neither the door nor a tiled planter seam exists here.
  block(2,0,0,60,41,25,'#c7d7e5','#91abcd','#b4c8db')
  wall(2,-.1,0,60,24,[2,46,60,10])
  for x in [2,60]:block(x,-.35,0,2,41,25,'#69718c','#94a7ba')
  for x in [9,41]:
   block(x,-.65,8,14,1,13,[x,48,14,8],'#4b536b')
   block(x-1,-1.7,7,16,2,1.5,'#838da4','#edf7fb')
  for x in [1.9,62.1]:
   for y in [6,23]:
    quad((x,y+12,21),(x,y,21),(x,y,10),(x,y+12,10),[9,48,14,8],.85)
  block(0,-3,24,64,47,3,[0,43,64,3],'#445368')
  # Clean roof repeats remove the chimney drawn into the original slope.
  for x in range(0,64,16):
   slope(x,-3,27,16,19,40,[4,20,16,24])
   slope(x,19,40,16,44,27,[4,10,16,6],.93)
  for a in [1,63]:
   quad((a,0,27),(a,19,40),(a,42,27),(a,42,27),'#448745')
  block(0,17,39,64,4,2,[4,17,16,3],'#94de6a')
  block(31,8,33,18,16,3,[31,34,18,5],'#957946')
  block(32,9,36,16,14,13,[32,23,16,11],'#b38542','#977338')
  block(32,9,48,16,14,2,'#d39239',[32,9,16,14])
  # One full-width planter with independent lip, foliage and blossoms.
  block(1,-7,0,62,7,7,[1,65,62,7],[1,56,62,10],'#947548')
  wall(2,-7.12,4,60,5,[2,62,60,5])
  for j,x in enumerate(range(8,57,8)):
   block(x-3,-6,7,6,5,1.6,'#298773','#45c296')
   block(x-2,-5.5,8.6,4,4,1.6,'#d99632' if j%2 else '#619acc','#ffc458' if j%2 else '#9acfff')
   slope(x-.5,-4,10.22,1,-3,10.22,'#fff5b4')
  return q
 if style in ('Center','Mart'):
  pc=style=='Center'; m=40; wallH=28
  # Scalloped eaves, hip slopes and recessed doorway. Keep the local lettering.
  blue='#396eac';red='#b22c38';dark=red if pc else blue
  lip=53 if pc else 44; roof=13 if pc else 4; start=lip+1
  block(3,0,0,w-6,43,28,'#b2c1d3','#a0b0c7','#c7d8e6')
  for x in [3,w-7]:block(x,-1,0,4,43,27,'#dae5f4','#c3d6e5','#afc6db')
  for x in [0,w-4]:
   for k in [4,23]:
    a=x+2 if x==0 else x+2
    quad((a,k+14,21),(a,k,21),(a,k,12),(a,k+14,12),[11,54,10,6] if pc else [34,49,12,7],.78)
  # Side panels use unmodified storefront pixels.
  for x,b in [(8,24),(56,w-8)]:
   if x<b:wall(x,-.25,0,b-x,28,[x,start,b-x,h-start])
  for x in [7,w-9]:wall(x,-.16,0,2,28,[8,start,1,h-start])
  block(24,-1,0,32,1,25,'#394665','#667990')
  wall(31,-1.1,0,18,21,[31,h-16,18,16])
  for x in [24,48]:
   block(x,-5,0,8,6,25,[x,h-17,8,17],'#93a7bd','#96a6b9')
  block(32,-4,0,16,3,1,'#515868','#9aaac3')
  # Three planes across the roof and a separate front fascia.
  block(1,-2,27,w-2,47,3,dark,dark)
  slope(7,-3,31,w-14,35,43,[8,roof-2,w-16,33])
  slope(7,35,43,w-14,45,31,[8,roof,w-16,8],.85)
  for i in [0,1]:
   a=7 if not i else w-7;b=0 if not i else w
   quad((a,35,43),(b,40,31),(b,1,30),(a,-3,31),[1 if not i else w-6,roof+4,5,23],.97 if not i else .77)
   quad((a,35,43),(b,40,31),(a,45,31),(a,45,31),dark)
   quad((b,1,30),(a,-3,31),(a,-3,26),(b,1,26),dark,.85)
  wall(7,-3,26,w-14,5,dark)
  # Stepped canopy follows the shape of the emblem, with no background rectangle.
  v=46 if pc else 30
  for a,b,y0,y1 in [(24,56,6,14),(25,55,5,6),(26,54,4,5),(32,48,3,4),(33,47,2,3),(34,46,1,2),(36,44,0,1),(32,48,14,15),(34,46,15,16),(35,45,16,17),(37,43,17,18)]:
   block(a-(0 if pc else 8),-7,22+18-y1,b-a,5,y1-y0,[a-(0 if pc else 8),v+y0,b-a,y1-y0],'#b3c5db','#859ab6')
  wall(34 if pc else 26,-7.2,25,12,12,[34 if pc else 26,v+3,12,12])
  return q
 # Procedural construction for the remaining styles.
 cut=max(1,min(w//8,6));D=max(18,min(76,end-top-10))
 H=max(12,end-eave);rise=min(16,max(5,(eave-top)//3))
 if style=='Terrace':rise=1
 block(2,0,0,w-4,D,H,[2,eave,w-4,end-eave],'#a2b3c4','#b0bfd0')
 for a in [2,w-4]:block(a,-.3,0,2,D,H,[a,eave,2,end-eave],'#9daebf')
 for x in [1.9,w-1.9]:
  for j in range(6,D-9,17):
   quad((x,j+10,H-4),(x,j,H-4),(x,j,H-11),(x,j+10,H-11),'#6689ae')
 block(0,-2,H,w,D+4,2,[0,eave-2,w,2],[0,eave-3,w,2])
 slope(cut,-2,H+2,w-2*cut,D*.72,H+rise+2,[cut,top,w-2*cut,eave-top-2])
 slope(cut,D*.72,H+rise+2,w-2*cut,D+2,H+2,[cut,top,w-2*cut,min(6,eave-top)],.81)
 for a,b in [(0,cut),(w,w-cut)]:
  quad((a,D+2,H+2),(b,D*.72,H+rise+2),(b,-2,H+2),(a,-2,H+2),[min(a,b),top,cut,eave-top-2],.91)
  quad((a,D+2,H+2),(b,D*.72,H+rise+2),(b,D+2,H+2),(b,D+2,H+2),[min(a,b),top,cut,3],.8)
 return q
