# Journey v1.0.3. Actor script, first challenge offset, trainer, badge.
bosses={
 0x40d439:(21,250,'Forest'),
 0x40fac0:(34,314,'Boulder'),
 0x4117b1:(34,315,'Cascade'),
 0x415514:(34,316,'Thunder'),
 0x41d0c6:(34,317,'Rainbow'),
 0x41f360:(34,318,'Soul'),
 0x4212e7:(34,319,'Volcano'),
 0x42564a:(34,320,'Marsh'),
 0x3ee613:(119,310,None),
 0x3ee9c4:(119,311,None),
 0x3eedc3:(132,312,None),
 0x3ef2ad:(119,313,None)
}
bossText={}
for where,a,t,g,x,y in leaders:
 offset,tid,badge=bosses[t]
 b=t+offset
 assert r[b]==92 and struct.unpack_from('<H',r,b+3)[0]==tid
 intro=ptr(b+5) if badge else ptr(b-16)
 if not badge:assert r[b-18:b-16]==b'\x0f\x00'
 bossText[tid]=(intro,badge)
 candidates.append((where,a,b,g,x,y))
# Champion's actor uses an event rather than a trainer script.
a=ptr(ptr(nodes[35,79]+4)+4)
assert struct.unpack_from('<H',r,0x3ef991)[0]==338
candidates.append((84,a,0x3ef98e,294,6,8))
bossText[338]=(0x3efacf,None)
# First-clear and repeat dialogue are separate in Journey.
repeatText={}
for script,(off,tid,badge) in bosses.items():
 if not badge:continue
 p=script+off
 addresses=[ptr(j+2) for j in range(p+32,p+160) if r[j:j+2]==b'\x0f\x00']
 repeatText[tid]=addresses[:2]
