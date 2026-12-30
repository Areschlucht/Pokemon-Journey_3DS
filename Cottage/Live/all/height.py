import numpy as np

def relief(ids, image, buildings, slot):
    # Height in world pixels. Quantize to two-pixel voxels.
    y,x=np.indices(image.shape,dtype=np.int32)
    t=ids[y//16,x//16]
    z=np.zeros_like(image)
    for start in [14,18,26,34]:
        mask=(t>=start)&(t<=start+(1 if start==14 else 3))
        row={14:0,18:1,26:2,34:3}[start]
        u=(x%16+16*((t.astype(int)-start)%2))-16
        v=y%16+16*row
        crown=42-u*u//14-(v-25)**2//26
        z[mask]=np.clip(np.minimum(crown,(62-v)*2),0,44)[mask]
    z &= 62
    surface=image.copy()
    # Pixel trims and eave positions in the ROM's original metatiles.
    profiles={
        1:[(10,47,72),(10,47,72),(10,47,72),(0,36,64),(1,41,64),(1,46,80)],
        2:[(8,47,80),(8,47,80),(8,47,80)],
        4:[(9,69,111),(17,60,80),(2,46,80),(1,43,80),(1,41,64),(11,51,80),(3,43,80)],
        5:[(6,42,64),(6,42,64),(8,42,64),(8,42,64),(8,42,64),(10,51,80),(1,46,80)],
        7:[(1,41,64),(10,51,80),(0,49,112)],
        8:[(8,59,128),(0,69,160),(8,59,128),(8,59,128),(8,42,80),(10,51,80),(0,26,48),(9,52,80)],
        9:[(13,40,64),(16,60,112),(16,60,112),(9,52,80),(0,45,80),(8,48,80),(8,84,219)],
        10:[(16,28,48),(1,41,64),(7,42,64),(1,46,80),(8,42,64),(10,51,80),(8,42,64)],
        11:[(10,47,80),(0,45,80),(0,40,64),(10,51,80),(1,41,64)],
        35:[(0,62,112)],41:[(5,42,64),(5,42,64),(1,41,64),(10,51,80)]
    }
    for index,(x0,y0,width,depth) in enumerate(buildings):
        x0*=16
        y0*=16
        rows=depth*16
        profiles_here=profiles.get(slot,[])
        start,eave,end=profiles_here[index] if index<len(profiles_here) else (8,rows*3//5,rows)
        end=min(end,rows)
        eave=min(eave,end-8)
        assert 0<=start<eave<end<=rows
        # The roof gets its own UV span. Odd heights tag vertical textured
        # walls. The face texels come from the original unprojected map.
        wall=min(62,end-eave)&~1
        left,right=x0+1,x0+width*16-1
        front=y0+end-1
        if slot==1 and index<3:
            # Green cottages. Original rows 8..15 are the rear roof,
            # 16..19 the ridge, 20..45 the slope and 46..71 the facade.
            # Remove the entire baked chimney (including its dark base)
            # from roof samples using the four-pixel tile repeat.
            side=32 if index==0 else 48
            roof=image[y0:y0+46,x0:x0+16*width].copy()
            roof[8:40,side-2:side+18]=roof[8:40,side-26:side-6]
            for j in range(8,71):
                if j<33:
                    tex=9+(j-8)*7//25
                    level=26+(j-8)*6//25
                elif j<39:
                    tex=16+min(3,j-33)
                    level=34
                else:
                    tex=20+(j-39)*26//32
                    level=26+(70-j)*6//31
                surface[y0+j,x0:x0+width*16]=roof[tex]
                z[y0+j,x0:x0+width*16]=level&~1
            # Recess the wall edges under the green trim.
            z[front,left:right]=27
            # Flat chimney pot with the original 3x3 grate, short brick
            # face and projecting base. No inherited height from the ridge.
            sx=x0+side
            for j in range(16):
                surface[y0+28+j,sx:sx+16]=image[y0+8+j,sx:sx+16]
                z[y0+28+j,sx:sx+16]=44
            for j in range(6):
                surface[y0+44+j,sx-2:sx+18]=image[y0+24+2*j,sx-2:sx+18]
                z[y0+44+j,sx-2:sx+18]=42-2*j
            # Project the flower beds, leaving the original door untouched.
            # The north cottage has one continuous box under its windows.
            beds=[(1,63)] if index==0 else [(1,16),(32,79)]
            for lo,hi in beds:
                bed=slice(x0+lo,x0+hi)
                surface[front,bed]=254
                for j in range(1,7):
                    z[front+j,bed]=10
                    surface[front+j,bed]=image[y0+55+((j-1)*8//5)+1,bed]
                # The vertical front samples rows 63..71 of the box artwork.
                z[front+7,bed]=9
                surface[front+7,bed]=255
            continue
        ridge=max(4,(end-start)//4)
        span=end-start-1
        rise=min(16,62-wall)
        for j in range(span):
            row=y0+start+j
            if j<ridge:
                frac=1-j/ridge
                tex=int(frac*(eave-start-1)*0.45)
            else:
                frac=(j-ridge)/(span-ridge)
                tex=int(frac*(eave-start))
            z[row,left:right]=(wall+int(rise*(1-frac)))&~1
            surface[row,left:right]=image[y0+start+tex,left:right]
        z[front,left:right]=wall|1
    z[:]=np.minimum(z,63)
    # Trace toward the sun. Upper two bits encode shade, penumbra, sun, highlight.
    light=np.full(z.shape,2,dtype=np.uint8)
    light[2:,2:]+=z[2:,2:]>z[:-2,:-2]+2
    for step in range(2,42,2):
        dy=step//2
        diff=z[:-dy,:-step].astype(np.int16)-z[dy:,step:]-step
        region=light[dy:,step:]
        region[diff>0]=np.minimum(region[diff>0],1)
        region[diff>6]=0
    return (z | (light<<6)).tobytes()+surface.tobytes()
