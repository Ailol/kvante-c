import math
import hashlib
from time import perf_counter_ns
from threading import Thread
import numpy as np
from fuse import *


def reference(first,second,a,b,sigma,winding,angles,epsilon):
    # Forward scatter, independent Gaussian construction and BLAS contraction.
    y,x=np.indices((128,128));u=(x+a*y)%128;v=(y+b*u)%128
    d=(np.arange(128)[None,:]-(np.arange(36)[:,None]+.5)*128/36+.5+64)%128-64
    g=np.exp(-.5*(d/sigma)**2);g/=g.sum(axis=1,keepdims=True);g=g*np.exp(2j*np.pi*winding*d/128)
    X=np.frombuffer(first,np.uint8).reshape(128,128,16)
    Y=np.frombuffer(second,np.uint8).reshape(128,128,16)
    scores=[]
    for packed in (X,X^Y):
        sheared=np.empty_like(packed);sheared[v,u]=packed
        bits=np.moveaxis(np.unpackbits(sheared,axis=-1,bitorder='little'),-1,0).astype(np.float64)*2-1
        scores.append(np.moveaxis((g@bits)@g.conj().T,0,-1))
    z=np.concatenate(scores,axis=-1)*np.exp(1j*angles[:,:,None]);k=np.abs(z.real)>epsilon
    return z,np.packbits((z.real>0)&k,axis=-1,bitorder='little'),np.packbits(k,axis=-1,bitorder='little')


def check(fn,first,second,a,b,sigma,winding,angles,epsilon,rng):
    known=rng.integers(0,256,SIZE,dtype=np.uint8);w=rng.integers(0,256,SIZE,dtype=np.uint8)&known;f=rng.integers(0,256,SIZE,dtype=np.uint8)
    inputs=(first,second,w.tobytes(),known.tobytes(),f.tobytes())
    fingerprints=tuple(hashlib.sha256(x).digest() for x in inputs)
    plan=Plan(a,b,sigma,winding,angles,epsilon)
    start=perf_counter_ns();out,e,cv,ck,z=plan.run(fn,*inputs,diagnostics=True);elapsed=perf_counter_ns()-start
    ref,rv,rk=reference(first,second,a,b,sigma,winding,angles,epsilon)
    err=np.max(np.abs(z-ref));np.testing.assert_allclose(z,ref,rtol=2e-12,atol=2e-12)
    assert cv==rv.tobytes() and ck==rk.tobytes()
    re=(w^rv.ravel())&known&rk.ravel()&f
    assert e==re.tobytes() and out==(w^re).tobytes()
    assert bytes(a^b for a,b in zip(out,e))==inputs[2]
    assert all(not(v&~k) for v,k in zip(out,inputs[3]))
    assert plan.run(fn,*inputs)[:4]==(out,e,cv,ck)
    assert tuple(hashlib.sha256(x).digest() for x in inputs)==fingerprints
    print(f'full register: {VIEW*VIEW*FEATURES} scores; error {err:.3g}; diagnostic tik {elapsed/1e6:.3f} ms; exact value/mask/event/inverse PASS',flush=True)
    return plan,inputs


def mailbox():
    m=Latest();z=bytes(SIZE);o=bytes([1])*SIZE
    m.publish(z,z,z);assert m.consume().seq==1;assert m.consume() is None
    m.publish(z,z,z);m.publish(o,o,o);s=m.consume();assert s.seq==3 and s.state==s.known==s.event==o
    d=m.pressure();assert d['generated']==3 and d['consumed']==2 and d['dropped']==1 and d['pending']==0
    seen=[]
    def producer():
        for i in range(2000):
            p=z if i%2 else o;m.publish(p,p,p)
    t=Thread(target=producer);t.start()
    while t.is_alive():
        s=m.consume()
        if s: seen.append(s.seq);assert s.state==s.known==s.event
    t.join();s=m.consume()
    if s: seen.append(s.seq)
    d=m.pressure();assert seen==sorted(set(seen)) and d['generated']==d['consumed']+d['dropped']+d['pending']
    print('Latest: consume acknowledges; overwrite count; immutable coherent snapshot; accounting PASS')


if __name__=='__main__':
    if not __debug__: raise SystemExit('run without -O')
    rng=np.random.default_rng(36);fn,release=open_kernel()
    try:
        a=rng.integers(0,256,SOURCE,dtype=np.uint8).tobytes();b=rng.integers(0,256,SOURCE,dtype=np.uint8).tobytes()
        plan,inputs=check(fn,a,b,1,1,3.,1,rng.uniform(-math.pi,math.pi,(VIEW,VIEW)),1e-9,rng)
        check(fn,bytes(SOURCE),bytes([255])*SOURCE,-3,5,2.5,-2,np.full((VIEW,VIEW),math.pi/2),1e-9,rng)
        zero=bytes(SIZE); allbits=bytes([255])*SIZE
        o,e,v,k,_=plan.run(fn,*inputs[:4],zero);assert o==inputs[2] and e==zero
        o,e,v,k,_=plan.run(fn,*inputs[:2],zero,allbits,allbits);assert o==v and e==v
        o,e,v,k,_=plan.run(fn,*inputs[:2],zero,zero,allbits);assert o==e==zero
        print('zero field, full field, unavailable retained plane PASS')
        times=[]
        for _ in range(5):
            start=perf_counter_ns();plan.run(fn,*inputs);times.append(perf_counter_ns()-start)
        print(f'median full fused tik {np.median(times)/1e6:.3f} ms; {1e9/np.median(times):.3f} tiks/s; target {TARGET_TIKS_NS} tiks/ns (not measured)')
        mailbox()
    finally: release()
