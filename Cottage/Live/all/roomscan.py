exec(open('index.py').read())
c=Counter(int(a[j])-base for j in np.where((a>=base+0x1210000)&(a<base+0x12d0000))[0] if int(a[j])-base in rooms and r[4*j+22]==8)
print(len(c),[(layout.index(i),n,words(i,2)) for i,n in c.most_common(24) if i in layout])
print(Counter(rooms.values()))
o=Image.new('RGB',(800,480))
for j,(i,n) in enumerate(c.most_common(20)):
 p,t,g=render(i);im=Image.fromarray(p[g]);im.save('/dev/shm/r%d.png'%layout.index(i));im.thumbnail((156,116));o.paste(im,(j%5*160,j//5*120))
o.save('/tmp/rs.png')
