exec(open('index.py').read())
for l in open('../coverage.txt'):
 n,*name,addr,count=l.split()
 if count!='0':print(n,layout.index(int(addr,16)),*name)
