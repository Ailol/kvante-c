import argparse
import ctypes as C
import math
from pathlib import Path
import random
import subprocess
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'elektromagnetik'))
from verify import native, vector
from projection import project

SIDE = 36
CELLS = SIDE * SIDE
NP = 256
SIZE = CELLS * (NP // 8)
TILES = SIZE // 128
Ctx = C.c_void_p * 6
ALL = bytes([255]) * SIZE


def plane(data):
    if not isinstance(data, bytes) or len(data) != SIZE:
        raise ValueError('expected immutable 41472-byte plane')
    return data


def delta(fn, a, b, f):
    buffers = [C.create_string_buffer(plane(x), SIZE) for x in (a,b,f)]
    out = C.create_string_buffer(SIZE)
    bases = [C.addressof(x) for x in (out,*buffers)]
    for i in range(0,SIZE,128):
        ctx = Ctx(*(x+i for x in bases), None, None)
        fn(C.byref(ctx))
    return out.raw


def jamflip(fn, retained, incoming, known, incoming_known, field):
    for a in (retained,incoming,known,incoming_known,field):
        plane(a)
    if any(x & ~k for x,k in zip(retained,known)) or any(x & ~k for x,k in zip(incoming,incoming_known)):
        raise ValueError('unknown bits must be canonical zero')
    admitted = bytes(a&b&c for a,b,c in zip(known,incoming_known,field))
    event = delta(fn,retained,incoming,admitted)
    return delta(fn,retained,event,ALL),event


def pixels(fn, values, known, angles):
    plane(values); plane(known)
    if len(angles)!=CELLS or not all(math.isfinite(a) for a in angles):
        raise ValueError('one finite angle per Fabrik cell')
    if any(v & ~k for v,k in zip(values,known)):
        raise ValueError('unknown bits must be canonical zero')
    x,y,reception = [],[],[]
    for i in range(0,SIZE,32):
        pair=[]; count=0
        for offset in (i,i+16):
            k=int.from_bytes(known[offset:offset+16],'little').bit_count()
            v=int.from_bytes(values[offset:offset+16],'little').bit_count()
            pair.append((2*v-k)/k if k else 0.)
            count+=k
        x.append(pair[0]); y.append(pair[1]); reception.append(count/NP)
    u,v=project(fn,vector(x),vector(y),vector(map(math.cos,angles)),vector(map(math.sin,angles)))
    rgb=bytearray()
    # Subdued linear palette interpolation. Reception is logical availability, not voltage.
    for a,b,r in zip(u,v,reception):
        q=(math.atan2(b,a)+math.pi)/(2*math.pi) if a or b else .5
        lo,hi,t=((121,159,190),(225,192,126),q*2) if q<.5 else ((225,192,126),(175,154,205),(q-.5)*2)
        rgb.extend(round(bg+(l+(h-l)*t-bg)*r) for bg,l,h in zip((8,11,19),lo,hi))
    return bytes(rgb)


def verify(d,j):
    rng=random.Random(36)
    known=rng.randbytes(SIZE); ik=rng.randbytes(SIZE); field=rng.randbytes(SIZE)
    retained=bytes(a&b for a,b in zip(rng.randbytes(SIZE),known))
    incoming=bytes(a&b for a,b in zip(rng.randbytes(SIZE),ik))
    source=retained,known,incoming,ik,field
    result,event=jamflip(d,*[retained,incoming,known,ik,field])
    expected=bytes(w^((w^v)&k&l&f) for w,v,k,l,f in zip(retained,incoming,known,ik,field))
    if result!=expected or delta(d,result,event,ALL)!=retained or any(v&~k for v,k in zip(result,known)):
        raise RuntimeError('JAMFLIP mismatch')
    zero=bytes(SIZE)
    if jamflip(d,retained,incoming,known,ik,zero)!=(retained,zero):
        raise RuntimeError('zero mask changed source')
    full,_=jamflip(d,retained,incoming,known,ik,ALL)
    if full!=bytes(w^((w^v)&k&l) for w,v,k,l in zip(retained,incoming,known,ik)):
        raise RuntimeError('full mask mismatch')
    # Independent single nanopixel in the last cell, no neighboring change.
    one=zero[:-1]+b'\x80'
    if jamflip(d,zero,one,ALL,ALL,one)!=(one,one):
        raise RuntimeError('individual np mismatch')
    print('324/324 native JAMFLIP tiles PASS; mask, inverse, unknown and single np')
    angles=[math.sin(i*.07)*math.pi for i in range(CELLS)]
    before=pixels(j,result,known,angles)
    after=pixels(j,result,known,[a+math.pi/2 for a in angles])
    local=angles.copy();local[-1]+=math.pi/2
    local_result=pixels(j,result,known,local)
    if len(before)!=CELLS*3 or before==after or local_result[:-3]!=before[:-3] or local_result[-3:]==before[-3:] or pixels(j,result,known,angles)!=before or pixels(j,zero,zero,angles)!=bytes((8,11,19))*CELLS or source!=(retained,known,incoming,ik,field):
        raise RuntimeError('pixel projection mismatch')
    print('1296/1296 Fabrik cells; 331776 np; RGB24, local angle, source retention PASS')
    return after


def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('--engine',default='kvante')
    ap.add_argument('--values',type=Path); ap.add_argument('--known',type=Path)
    ap.add_argument('--angle',type=float,default=0.)
    ap.add_argument('--out',type=Path)
    args=ap.parse_args()
    if (args.values is None)!=(args.known is None):
        ap.error('provide both --values and --known')
    with tempfile.TemporaryDirectory() as tmp:
        op=Path(tmp)/'delta.op'
        subprocess.run([args.engine,'--emit','03',str(op)],check=True)
        d,release_d=native(op.read_bytes(),Ctx)
        try:
            j,release_j=native()
            try:
                if args.values:
                    rgb=pixels(j,args.values.read_bytes(),args.known.read_bytes(),[math.radians(args.angle)]*CELLS)
                else:
                    rgb=verify(d,j)
                if args.out:
                    with args.out.open('xb') as f:
                        f.write(b'P6\n36 36\n255\n'+rgb)
                    print('pixels [=]',args.out)
            finally:
                release_j()
        finally:
            release_d()

if __name__=='__main__':
    main()
