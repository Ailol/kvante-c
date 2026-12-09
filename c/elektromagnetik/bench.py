import ctypes as C
import hashlib
import mmap
import pathlib
import platform
import statistics
import struct
import time

def main():
    if not __debug__:
        raise SystemExit("run without Python -O")
    if platform.system() != "Linux" or platform.machine() != "x86_64" or "avx2" not in pathlib.Path("/proc/cpuinfo").read_text().split():
        raise SystemExit("Linux x86-64 AVX2 required")
    code = bytes.fromhex(pathlib.Path(__file__).with_name("jam.hex").read_text())
    if hashlib.sha256(code).hexdigest() != "12a5c0c9e85771881bf649ba8b4e79d146f40032990a38f6a0ff151df6db2476":
        raise SystemExit("unexpected JAM opcode bytes")
    b = bytearray.fromhex("41 54 41 55 48 83 EC 28 49 89 FC 49 89 F5 4D 85 ED 74 13 4C 89 E1 E8 00 00 00 00 49 83 C4 38 49 FF CD 75 EF 48 83 C4 28 41 5D 41 5C C3")
    call = b.index(0xe8)
    start = call-3
    end = b.index(bytes.fromhex("48 83 C4 28"))
    jz, jnz = b.index(0x74), b.index(0x75)
    b[jz+1] = (end-jz-2)&255
    b[jnz+1] = (start-jnz-2)&255
    b[call+1:call+5] = struct.pack("<i",len(b)-call-5)
    b += code
    m = mmap.mmap(-1,len(b),prot=mmap.PROT_READ|mmap.PROT_WRITE)
    try:
        m.write(b)
        addr = C.addressof(C.c_char.from_buffer(m))
        libc = C.CDLL(None,use_errno=True)
        libc.mprotect.argtypes = [C.c_void_p,C.c_size_t,C.c_int]
        if libc.mprotect(addr,len(b),mmap.PROT_READ|mmap.PROT_EXEC):
            raise OSError(C.get_errno(),"mprotect")
        P,D = C.c_void_p,C.c_double
        Ctx = P*7
        fn = C.CFUNCTYPE(None,P,C.c_size_t)(addr)
        for tiles in (1,17496):
            n=16*tiles
            arr=[(D*n)() for _ in range(6)]
            scale=(D*16)(*([.25]*16))
            for k in range(1,6):
                for i in range(n):
                    arr[k][i]=k*k+(i%11)*(k%2)
            contexts=(Ctx*tiles)(*(Ctx(*[C.addressof(v)+128*j for v in arr],C.addressof(scale)) for j in range(tiles)))
            if tiles==1:
                contexts=(Ctx*100000)(*([contexts[0]]*100000))
                reps=100000
            else:
                reps=tiles
            fn(contexts,reps)
            assert all(arr[0][i]==arr[1][i]+.25*((arr[2][i]-arr[3][i])-(arr[4][i]-arr[5][i])) for i in range(n))
            samples=[]
            for _ in range(15):
                t=time.perf_counter_ns()
                fn(contexts,reps)
                samples.append(time.perf_counter_ns()-t)
            med=statistics.median(samples)
            print(f"{tiles} distinct tiles; {reps} calls; median {med:.0f} ns; {med/reps:.2f} ns/tile")
    finally:
        m.close()

if __name__=="__main__":
    main()
