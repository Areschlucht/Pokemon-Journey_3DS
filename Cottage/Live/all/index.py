exec(open('art.py').read())
exec(open('scan.py').read())
from collections import Counter
idx=0x12c568c//4
l=h=idx
while base<a[l-1]<base+len(r):l-=1
while base<a[h]<base+len(r):h+=1
layout=[int(x)-base for x in a[l:h]]
if __name__=='__main__' and sys.argv[-1]=='list':
 print(hex(l*4),hex(h*4),len(layout),len(set(layout)),len(set(rooms)-set(layout)))
 print(Counter((hex(int(a[i//4+4])),rooms.get(i)) for i in layout))
 print([hex(i) for i in layout[:6]],[(i,hex(layout[i])) for i in range(len(layout)) if layout[i] in (0x128a7cc,0x1218a3c)])
