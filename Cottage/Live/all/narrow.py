p='models.py'
s=open(p).read()
i=s.index(' if style in')
s=s[:i]+''' if style=='Window':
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
''' +s[i:]
open(p,'w').write(s)
