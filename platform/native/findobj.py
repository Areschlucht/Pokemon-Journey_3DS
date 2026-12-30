import numpy as np,struct
r=open('/dev/shm/full/Journey.gba','rb').read()
a=np.frombuffer(r,'<u4');base=0x8000000
v=(a>=base)&(a<base+len(r)-64)&(a%4==0)
def runs(v):
 z=np.where(np.diff(np.r_[False,v,False]))[0].reshape(-1,2)
 return sorted([(int(y-x),hex(x*4)) for x,y in z],reverse=True)[:12]
print(runs(v))
p=(a-base)//4
q=p%len(a)
print(runs(v&((a[q]&65535)==65535)))
print(runs(v&((a[q+2]&65535)==16)))
print(runs(v&v[(q+7)%len(a)]))
