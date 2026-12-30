exec(open('index.py').read())
def idsFor(i):
 w,h,_,g=words(i,4)
 return np.frombuffer(r,'<u2',w*h,g-base).reshape(h,w)&1023
if __name__=='__main__':
 for pri in (0x8ed5cb0,0x8cb80b8):
  for n,i in enumerate(layout):
   if words(i,6)[4]!=pri:continue
   t=idsFor(i);count=0
   for y,x in zip(*np.where((t==26)|(t==30))):
    if y and y+1<len(t) and list(t[y-1:y+2,x:x+2].flatten()) in [[14,15,26,27,34,35],[14,15,30,31,38,39]]:
     print(n,y,x,t[y,x]);count+=1;break
   if count:break
  print([(n,idsFor(i).shape) for n,i in enumerate(layout) if words(i,6)[4]==pri and np.isin(idsFor(i),range(26,34)).any()])
