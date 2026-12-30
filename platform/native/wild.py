exec(open('dex.py').read())
import numpy as np
a=np.frombuffer(r,'<u4');starts=np.where((a&65535)==0x1325)[0]
for k in starts:
 for b in a[k+1:k+7]:
  p=int(b)-0x8000000
  if 0<p<len(r)-8 and 0<r[p]<100 and 0<ptr(p+4)<len(r)-48:
   q=ptr(p+4);print(hex(4*k),hex(p),r[q:q+24].hex(' ',4))
