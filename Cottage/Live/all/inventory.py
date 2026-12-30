exec(open('treelist.py').read().split("if __name__")[0])
from collections import Counter
import functools
unpack=functools.lru_cache(None)(unpack)
for n in [40,344,414,351,108,190]:
 p,t,g=render(layout[n]);print(n,words(layout[n],6)[4],Counter(map(int,t.flat)).most_common(15))
 if n in [40,344]:
  y,x=(24,12) if n==40 else (34,8)
  m=g[(y-1)*16:(y+2)*16,x*16:x*16+32]
  print(np.unique(m,return_counts=True));Image.fromarray(p[m]).resize((128,192),0).save('/tmp/tree%d.png'%n)
