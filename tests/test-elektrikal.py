import ctypes as C
import mmap
import pathlib
import random
import struct
import subprocess
import sys
import tempfile

U=C.c_uint64
P=C.c_void_p
M=(1<<64)-1
keep=[]
def native(b,signature):
    m=mmap.mmap(-1,len(b),prot=mmap.PROT_READ|mmap.PROT_WRITE)
    m.write(b)
    addr=C.addressof(C.c_char.from_buffer(m))
    lib=C.CDLL(None,use_errno=True)
    lib.mprotect.argtypes=[P,C.c_size_t,C.c_int]
    assert lib.mprotect(addr,len(b),mmap.PROT_READ|mmap.PROT_EXEC)==0
    keep.append(m)
    return signature(addr),addr
emit,_=native(bytes.fromhex('48 89 f8 49 89 c8 89 f1 ff e0'),C.CFUNCTYPE(C.c_uint32,P,C.c_uint32,P,U))
invoke,_=native(bytes.fromhex('48 89 f8 48 89 f1 ff e0'),C.CFUNCTYPE(None,P,P))
root=pathlib.Path(__file__).resolve().parents[1]
_,bus=native((root/'elektrikal/bus.op').read_bytes(),C.CFUNCTYPE(None))
rng=random.Random(42)
sizes=[]
kernels=[]
ntests=0
arr=lambda x:(U*len(x))(*x)
ptr=C.addressof
rol=lambda v,p:((v<<(p%64))|(v>>((64-p)%64)))&M
for op in range(10):
    buf=(C.c_ubyte*256)(*[0xa5]*256)
    size=emit(bus,op,ptr(buf)+1,254)
    assert size and buf[0]==buf[size+1]==0xa5
    before=bytes(buf)
    assert emit(bus,op,ptr(buf)+1,size-1)==0 and bytes(buf)==before
    sizes.append(size)
    kernels.append(bytes(buf)[1:size+1])
    _,fn=native(kernels[-1],C.CFUNCTYPE(None))
    for t in range(128):
        av=[rng.getrandbits(64) for _ in range(16)]
        bv=[rng.getrandbits(64) for _ in range(16)]
        kv=[rng.getrandbits(64) for _ in range(16)]
        phase=rng.randrange(256)
        count=t%4
        a,b,k,out=arr(av),arr(bv),arr(kv),arr([0]*16)
        stream=[rng.getrandbits(64) for _ in range(16*count)]
        s=arr(stream)
        ctx=arr([ptr(out),ptr(a),ptr(b),ptr(k),phase,count])
        if op in (1,2):
            chain=[a]
            for _ in range(4):
                chain.append(arr([ptr(chain[-1])]))
            ctx[1]=ptr(chain[-1])
            expected=ptr(a) if op==1 else ptr(chain[-1])
            invoke(fn,ptr(ctx))
            assert out[0]==expected
        elif op==0:
            invoke(fn,ptr(ctx))
            assert list(out)==[0]*16
        elif op in (3,4,5,9):
            invoke(fn,ptr(ctx))
            y=[rol(v,phase) for v in bv]
            exp=[((x^z)&m) if op in (3,4) else ((x|z)&m) if op==5 else (x^q^((x&q)<<1))&M for x,z,m,q in zip(av,bv,kv,y)]
            assert list(out)==exp
        elif op in (6,7):
            invoke(fn,ptr(ctx))
            assert list(a)==[rol(av[0],phase if op==6 else -phase)]+av[1:]
        else:
            ctx[1]=ptr(s)
            invoke(fn,ptr(ctx))
            exp=bv[:]
            for j in range(count):
                for i in range(16):
                    exp[i]^=(stream[j*16+i]^stream[j*16+(i+1)%16])&kv[i]
            assert list(out)==exp
        ntests+=1
assert emit(bus,10,ptr(buf),256)==0
assert emit(bus,0,0,256)==0
print('PASS',ntests,'semantic cases; 10 capacity checks; invalid opcode/null output; sizes',sizes)
K=str(pathlib.Path(sys.argv[1] if len(sys.argv)>1 else root/'kvante').resolve())
with tempfile.TemporaryDirectory() as td:
    p=pathlib.Path(td)
    src=p/'input.kv'
    ctx=p/'context.bin'
    for op,kernel in enumerate(kernels):
        out=p/('%02d.op'%op)
        subprocess.check_call([K,'--emit','%02d'%op,str(out)])
        assert out.read_bytes()==kernel
        assert subprocess.run([K,'--emit','%02d'%op,str(out)]).returncode==1
    for trial in range(50):
        a,b,k=([rng.getrandbits(64) for _ in range(16)] for _ in range(3))
        ph=rng.randrange(256)
        ops=[rng.randrange(3,10) for _ in range(20)]
        ctx.write_bytes(struct.pack('<49Q',*a,*b,*k,ph))
        src.write_bytes(bytes(ops+[0]))
        for op in ops:
            if op in (3,4): a=[(x^y)&m for x,y,m in zip(a,b,k)]
            elif op==5: a=[(x|y)&m for x,y,m in zip(a,b,k)]
            elif op in (6,7): a[0]=rol(a[0],ph if op==6 else -ph)
            elif op==8: a=[b[i]^((a[i]^a[(i+1)%16])&k[i]) for i in range(16)]
            else: a=[(x^y^((x&y)<<1))&M for x,y in zip(a,[rol(v,ph) for v in b])]
        assert [int(x,16) for x in subprocess.check_output([K,'--elektrikal',str(src),str(ctx)]).split()]==a
    for data in [b'',b'\x01\x00',b'\x02\x00',b'\x03',b'\x03\x00\x04\x00',b'\x0a\x00']:
        src.write_bytes(data)
        assert subprocess.run([K,'--elektrikal',str(src)],capture_output=True).returncode==3
for scale,factor,unit in [('nano',100,'ns'),('pico',100000,'ps')]:
    for v in [0,1,316425,2**64-1]:
        assert subprocess.check_output([K,'--tiks',scale,str(v)]).decode().strip()==f'{v*factor} {unit}'
    assert subprocess.run([K,'--tiks',scale,str(2**64)]).returncode==2
print('PASS: 50 randomized 20-op pipelines; six invalid streams; 10 exact CLI emissions and no-overwrite checks; 8 exact Tiks conversions; two overflowing inputs')
