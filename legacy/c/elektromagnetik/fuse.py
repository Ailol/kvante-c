import ctypes as C
from dataclasses import dataclass
from pathlib import Path
import math
from threading import Lock
from time import perf_counter_ns
import numpy as np
from verify import native

BASE, VIEW, FEATURES = 128, 36, 256
SOURCE = BASE*BASE*16
SIZE = VIEW*VIEW*32
CONTEXT = C.c_void_p*16
TARGET_TIKS_NS = 240
TARGET_PRESENT_S = 1000


def gaussian(sigma, winding):
    if not math.isfinite(sigma) or sigma <= 0 or not isinstance(winding, int):
        raise ValueError('positive finite sigma and integer winding required')
    d = (np.arange(BASE)[None,:] - ((np.arange(VIEW)[:,None]+.5)*BASE/VIEW-.5) + BASE/2)%BASE-BASE/2
    # Shift the exponent before exp to avoid underflow of every weight.
    d2=d*d
    with np.errstate(over='ignore',under='ignore'):
        g=np.exp(-.5*((d2-d2.min(axis=1,keepdims=True))/sigma)/sigma)
    g/=g.sum(axis=1,keepdims=True)
    return g*np.exp(2j*np.pi*winding*d/BASE)


@dataclass(frozen=True)
class Snapshot:
    seq: int
    state: bytes
    known: bytes
    event: bytes


class Latest:
    def __init__(self):
        self.lock=Lock()
        self.slot=None
        self.generated=self.consumed=self.dropped=0
        self.start=perf_counter_ns()

    def publish(self,state,known,event):
        if any(type(x) is not bytes or len(x)!=SIZE for x in (state,known,event)):
            raise ValueError('immutable complete planes required')
        with self.lock:
            if self.slot is not None: self.dropped+=1
            self.generated+=1
            self.slot=Snapshot(self.generated,state,known,event)
            return self.generated

    def consume(self):
        with self.lock:
            value=self.slot
            if value is not None:
                self.consumed+=1
                self.slot=None
            return value

    def pressure(self):
        with self.lock:
            seconds=max(1,perf_counter_ns()-self.start)/1e9
            return dict(seconds=seconds,generated=self.generated,consumed=self.consumed,dropped=self.dropped,pending=int(self.slot is not None),kore_tiks_s=self.generated/seconds,consumed_s=self.consumed/seconds,dropped_s=self.dropped/seconds)


class Plan:
    def __init__(self,a=1,b=1,sigma=3.,winding=1,angles=None,epsilon=1e-9):
        if not isinstance(a,int) or not isinstance(b,int): raise ValueError('integer shear')
        if not math.isfinite(epsilon) or epsilon<0: raise ValueError('nonnegative finite epsilon')
        self.epsilon=epsilon
        v,u=np.indices((BASE,BASE))
        y=(v-(b%BASE)*u)%BASE
        x=(u-(a%BASE)*y)%BASE
        self.offset=np.ascontiguousarray((y*BASE+x)*16,dtype=np.uint32)
        self.g=gaussian(sigma,winding)
        angle=np.zeros((VIEW,VIEW)) if angles is None else np.asarray(angles,dtype=np.float64)
        if angle.shape!=(VIEW,VIEW) or not np.isfinite(angle).all(): raise ValueError('finite 36x36 angles')
        self.horizontal=np.ascontiguousarray(self.g.conj())
        self.vertical=np.ascontiguousarray(np.exp(1j*angle.T)[:,:,None]*self.g[None,:,:])
        for x in (self.offset,self.g,self.horizontal,self.vertical):
            if not np.isfinite(x).all(): raise ValueError('nonfinite plan')
            x.flags.writeable=False

    def run(self,fn,first,second,retained,known,field,diagnostics=False):
        for data,n in ((first,SOURCE),(second,SOURCE),(retained,SIZE),(known,SIZE),(field,SIZE)):
            if type(data) is not bytes or len(data)!=n: raise ValueError('wrong immutable plane size')
        w,k,f=(np.frombuffer(x,np.uint8).reshape(VIEW,VIEW,32) for x in (retained,known,field))
        if np.any(w & ~k): raise ValueError('noncanonical unknown')
        out=w.copy(); event=np.zeros_like(w); ck=np.zeros_like(w); cv=np.zeros_like(w)
        scratch=np.empty((BASE,8),np.float64)
        sr=np.empty((VIEW,VIEW,FEATURES),np.float64) if diagnostics else None
        si=np.empty_like(sr) if diagnostics else None
        # Column-local input/output tiles, no sheared/unpacked source or full complex scratch.
        addr=lambda x: x.ctypes.data
        p,q=(np.frombuffer(x,np.uint8) for x in (first,second))
        eps=C.c_uint64.from_buffer_copy(C.c_double(self.epsilon)).value
        for j in range(VIEW):
            cw,cknown,cf=(np.ascontiguousarray(x[:,j]) for x in (w,k,f))
            co=cw.copy(); ce=np.zeros_like(cw); cn=np.zeros_like(cw); cc=np.zeros_like(cw)
            r=np.empty((VIEW,FEATURES),np.float64) if diagnostics else None
            i=np.empty_like(r) if diagnostics else None
            ctx=CONTEXT(addr(p),addr(q),addr(self.offset),addr(self.horizontal[j]),addr(self.vertical[j]),addr(scratch),addr(r) if diagnostics else None,addr(i) if diagnostics else None,addr(cw),addr(cknown),addr(cf),addr(co),addr(ce),addr(cn),eps,addr(cc))
            fn(C.byref(ctx))
            out[:,j]=co;event[:,j]=ce;ck[:,j]=cn;cv[:,j]=cc
            if diagnostics: sr[:,j]=r;si[:,j]=i
        return out.tobytes(),event.tobytes(),cv.tobytes(),ck.tobytes(),(sr+1j*si if diagnostics else None)


def open_kernel():
    return native(bytes.fromhex(Path(__file__).with_name('fuse.hex').read_text()),CONTEXT)
