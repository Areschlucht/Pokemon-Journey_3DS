exec(open('art.py').read())
exec(open('scan.py').read())
from collections import Counter
import json
print([hex(int(i*4)) for i in np.where(a==0x928a7cc)[0]])
for j in np.where(a==0x928a7cc)[0]:print([hex(int(i)) for i in a[j-3:j+4]])
print(Counter(rooms.values()))
print(len(set(a[i//4+4] for i in rooms)))
