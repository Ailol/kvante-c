import ctypes as C
import math
import random
from verify import native, vector, Ctx, N, SITES, D


def project(fn, x, y, c, s):
    n = len(x)
    if not n or n % 16 or any(len(a) != n for a in (y, c, s)):
        raise ValueError('whole 1024-bit fields required')
    u, v, t = (D*n)(), (D*n)(), (D*n)()
    z = (D*16)()
    zero = C.addressof(z)
    bases = [C.addressof(a) for a in (x,y,c,s,u,v,t)]
    for offset in range(0,n*8,128):
        X,Y,A,B,U,V,T = (a+offset for a in bases)
        for args in ((T,zero,X,zero,zero,zero,A),
                     (U,T,zero,zero,Y,zero,B),
                     (T,zero,Y,zero,zero,zero,A),
                     (V,T,X,zero,zero,zero,B)):
            ctx = Ctx(*args)
            fn(C.byref(ctx))
    return u,v


def close(a,b):
    return math.isclose(a,b,rel_tol=2e-12,abs_tol=2e-12)


def check(fn,x,y,c,s):
    retained = tuple(bytes(a) for a in (x,y,c,s))
    u,v = project(fn,x,y,c,s)
    for a,b,k,l,p,q in zip(x,y,c,s,u,v):
        if not (close(p,k*a-l*b) and close(q,l*a+k*b) and close(p*p+q*q,a*a+b*b)):
            raise RuntimeError('rotation or norm mismatch')
    rx,ry = project(fn,u,v,c,vector(-a for a in s))
    if not all(close(a,b) for a,b in zip(x,rx)) or not all(close(a,b) for a,b in zip(y,ry)):
        raise RuntimeError('inverse mismatch')
    if retained != tuple(bytes(a) for a in (x,y,c,s)):
        raise RuntimeError('retained field changed')
    if tuple(bytes(a) for a in project(fn,x,y,c,s)) != (bytes(u),bytes(v)):
        raise RuntimeError('projection drift')


def verify(fn):
    rng = random.Random(36)
    for _ in range(256):
        x,y = (vector(rng.uniform(-8,8) for _ in range(16)) for _ in range(2))
        theta = [rng.uniform(-math.pi,math.pi) for _ in range(16)]
        check(fn,x,y,vector(map(math.cos,theta)),vector(map(math.sin,theta)))
    for c,s in ((1,0),(0,1),(-1,0),(0,-1)):
        check(fn,vector(range(16)),vector(range(16,32)),vector([c]*16),vector([s]*16))
    print('260/260 projection tiles PASS; source bytes unchanged')
    theta = [2*math.pi*(i%N)/N for i in range(SITES)]
    check(fn,vector(math.sin(t) for t in theta),vector(math.cos(t) for t in theta),vector(map(math.cos,theta)),vector(map(math.sin,theta)))
    print('36^3 projection: 46656 sites PASS; inverse, norm and no drift')


if __name__ == '__main__':
    fn, release = native()
    try:
        verify(fn)
    finally:
        release()
