"""Smol tile stream reader. Format reference: rh-hideout/pokeemerald-expansion src/decompress.c."""
import struct

def unpack(data,pos):
    a,b=struct.unpack_from('<II',data,pos)
    mode=a&15
    state=b&63
    ns=a>>18
    nl=b>>19
    pos+=8
    def table():
        nonlocal pos
        packed=struct.unpack_from('<III',data,pos)
        pos+=12
        freq=[v>>k&63 for v in packed for k in range(0,30,6)]
        freq.append(sum((v>>30)<<(2*i) for i,v in enumerate(packed)))
        assert sum(freq)==64
        return [(s,7-j.bit_length(),j) for s,f in enumerate(freq) for j in range(f,2*f)]
    lo=table() if mode>=4 else None
    sy=table() if mode in (2,3,5,6) else None
    bit=0
    def decode(tab,n,delta=False):
        nonlocal bit,state
        out=bytearray()
        v=0
        for _ in range(n):
            pair=0
            for shift in (0,4):
                sym,k,j=tab[state]
                v=(v+sym)&15 if delta else sym
                pair|=v<<shift
                bits=struct.unpack_from('<H',data,pos+bit//8)[0]>>(bit%8)
                state=(j<<k)-64+(bits&((1<<k)-1))
                bit+=k
            out.append(pair)
        return out
    tail=pos+4*((b>>6)&8191)
    inst=decode(lo,nl) if lo else data[tail+2*ns:tail+2*ns+nl]
    raw=decode(sy,2*ns,mode in (3,6)) if sy else data[tail:tail+2*ns]
    values=iter(struct.unpack('<%dH'%ns,raw))
    stream=iter(inst)
    def number(x):
        return x if x<128 else (x&127)+128*next(stream)
    out=[]
    for op in stream:
        length=number(op)
        dist=number(next(stream))
        if length:
            out.append(next(values))
            for _ in range(length):out.append(out[-dist])
        else:
            for _ in range(dist):out.append(next(values))
    assert len(out)==2*((a>>4)&16383)
    return struct.pack('<%dH'%len(out),*out)

_smol=unpack
def unpack(data,pos):
    if data[pos:pos+4]!=b'\x10\0\x30\0':return _smol(data,pos)
    size=12288
    out=bytearray();pos+=4
    while len(out)<size:
        op=data[pos];pos+=1
        for bit in range(7,-1,-1):
            if len(out)>=size:break
            if op&(1<<bit):
                a,b=data[pos:pos+2];pos+=2
                d=((a&15)<<8)+b+1
                for _ in range((a>>4)+3):out.append(out[-d])
            else:out.append(data[pos]);pos+=1
    return bytes(out[:size])
