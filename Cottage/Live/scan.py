a=np.frombuffer(r,'<u4');base=0x8000000
idx=np.where((a>=base+0x1210000)&(a<base+0x12d0000))[0]
rooms={}
for j in idx:
 i=int(a[j])-base
 if i%4 or not 1<=a[i//4]<=120 or not 1<=a[i//4+1]<=120 or not all(base<k<base+len(r) for k in a[i//4+2:i//4+6]):continue
 if not base<a[j+1]<base+len(r) or not base<a[j+2]<base+len(r):continue
 if r[j*4+22]<=10 and r[j*4+23]<=1:rooms[i]=r[j*4+22]
