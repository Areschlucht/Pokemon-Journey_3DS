def regions(a,r,layout,base):
 import numpy as np
 areas={}
 for j in np.where((a>=base+0x1210000)&(a<base+0x12d0000))[0]:
  if not base<a[j+1]<base+len(r) or not base<a[j+2]<base+len(r) or r[4*j+22] not in (1,3,6):continue
  i=int(a[j])-base
  if i not in layout:continue
  sec=r[4*j+20];adr=int(a[(0xeebe84+8*(sec-88))//4])-base
  name=''.join(chr(c-122 if c<213 else c-116) if 187<=c<=238 else str(c-161) if 161<=c<=170 else ' ' for c in r[adr:adr+25].split(b'\xff')[0]).strip()
  areas[layout.index(i)]=name.title()
 return areas
