exec(open('index.py').read())
def ids(n):
 w,h,_,g=words(layout[n],4)
 return np.frombuffer(r,'<u2',w*h,g-base).reshape(h,w)&1023
for n,x,y,ns in [(56,7,13,[51,56,59,61,64,65,357,365,367,370,373]),(56,18,8,[51,56,59,61,64,65,357,365,367,370,373]),(111,11,5,[108,109,110,111]),(74,51,2,[74,380]),(54,22,22,[54,360]),(195,15,16,[201,302,303]),(49,20,10,[49,167,354])]:
 v=ids(n)[y,x];print(n,x,y,v,[(k,list(zip(*np.where(ids(k)==v)[::-1]))[:10]) for k in ns])
for n in [51,53,59,61,64,65,109,110,111,357,359,365,367,370,373,380]:
 ar=ids(n); print(n,[(int(x),int(y)) for y,x in zip(*np.where(ar==98))][:10])
