import ctypes as C
import hashlib
import math
import mmap
import os
import platform
import random
from pathlib import Path

N = 36
SITES = N ** 3
D = C.c_double
P = C.c_void_p
Ctx = P * 7
HEX = Path(__file__).with_name('jam.hex')


def native(code=None, context=Ctx):
    if platform.machine().lower() not in ('amd64', 'x86_64') or C.sizeof(P) != 8:
        raise SystemExit('x86-64 required')
    if code is None:
        code = bytes.fromhex(HEX.read_text())
    allowed = {P*16: 'c6baac232cda82fef1b270b1c2163aa1bba9fa8050756975658177c3ffb26c4a', Ctx: '12a5c0c9e85771881bf649ba8b4e79d146f40032990a38f6a0ff151df6db2476', P*6: '1cb8825982bcfb934680e7dc09e8ebbfbc32911e80451f90ea71c04af8c9a59e'}
    if hashlib.sha256(code).hexdigest() != allowed.get(context):
        raise SystemExit('unexpected native opcode bytes')
    if os.name == 'nt':
        k = C.WinDLL('kernel32', use_last_error=True)
        k.IsProcessorFeaturePresent.argtypes = [C.c_ulong]
        k.IsProcessorFeaturePresent.restype = C.c_int
        if not k.IsProcessorFeaturePresent(40):
            raise SystemExit('AVX2 required')
        k.VirtualAlloc.argtypes = [P, C.c_size_t, C.c_ulong, C.c_ulong]
        k.VirtualAlloc.restype = P
        k.VirtualProtect.argtypes = [P, C.c_size_t, C.c_ulong, C.POINTER(C.c_ulong)]
        k.VirtualProtect.restype = C.c_int
        k.VirtualFree.argtypes = [P, C.c_size_t, C.c_ulong]
        k.VirtualFree.restype = C.c_int
        k.GetCurrentProcess.restype = P
        k.FlushInstructionCache.argtypes = [P, P, C.c_size_t]
        k.FlushInstructionCache.restype = C.c_int
        addr = k.VirtualAlloc(None, len(code), 0x3000, 4)
        if not addr:
            raise C.WinError(C.get_last_error())
        C.memmove(addr, code, len(code))
        old = C.c_ulong()
        if not k.VirtualProtect(addr, len(code), 0x20, C.byref(old)) or not k.FlushInstructionCache(k.GetCurrentProcess(), addr, len(code)):
            k.VirtualFree(addr, 0, 0x8000)
            raise C.WinError(C.get_last_error())
        return C.CFUNCTYPE(None, C.POINTER(context))(addr), lambda: k.VirtualFree(addr, 0, 0x8000)
    if platform.system() != 'Linux' or 'avx2' not in Path('/proc/cpuinfo').read_text().split():
        raise SystemExit('Linux x86-64 AVX2 or Windows x64 AVX2 required')
    code = bytes.fromhex('48 89 F9') + code
    mem = mmap.mmap(-1, len(code), prot=mmap.PROT_READ | mmap.PROT_WRITE)
    mem.write(code)
    addr = C.addressof(C.c_char.from_buffer(mem))
    libc = C.CDLL(None, use_errno=True)
    libc.mprotect.argtypes = [P, C.c_size_t, C.c_int]
    libc.mprotect.restype = C.c_int
    if libc.mprotect(addr, len(code), mmap.PROT_READ | mmap.PROT_EXEC):
        mem.close()
        raise OSError(C.get_errno(), 'mprotect')
    return C.CFUNCTYPE(None, C.POINTER(context))(addr), mem.close


def vector(values):
    values = list(values)
    return (D * len(values))(*values)


def jam(fn, w, ap, am, bp, bm, scale):
    n = len(w)
    if n % 16 or any(len(a) != n for a in (ap, am, bp, bm)):
        raise ValueError('whole 1024-bit tiles required')
    out = (D * n)()
    k = (D * 16)(*([scale] * 16))
    bases = [C.addressof(a) for a in (out, w, ap, am, bp, bm)]
    for i in range(0, n * 8, 128):
        ctx = Ctx(*(a + i for a in bases), C.addressof(k))
        fn(C.byref(ctx))
    return out


def neighbors(axis, sign):
    return [i + (((i // (N**axis) + sign) % N) - (i // (N**axis)) % N) * N**axis for i in range(SITES)]


def update(fn, w, v, step, forward):
    shifted = [[vector(a[i] for i in neighbors(axis, 1 if forward else -1)) for axis in range(3)] for a in v]
    out = []
    for i in range(3):
        j, k = (i+1)%3, (i+2)%3
        ap, am = shifted[k][j], v[k]
        bp, bm = shifted[j][k], v[j]
        if not forward:
            ap, am, bp, bm = am, ap, bm, bp
        out.append(jam(fn, w[i], ap, am, bp, bm, step))
    return out


def div(v, forward):
    ids = [neighbors(i, 1 if forward else -1) for i in range(3)]
    sign = 1 if forward else -1
    return [sum(sign*(v[i][ids[i][j]]-v[i][j]) for i in range(3)) for j in range(SITES)]


def verify(fn):
    rng = random.Random(36)
    for _ in range(256):
        a = [vector(rng.randrange(-128,129)/8 for _ in range(16)) for _ in range(5)]
        p = jam(fn, *a, 0.25)
        assert list(p) == [w+0.25*((ap-am)-(bp-bm)) for w,ap,am,bp,bm in zip(*a)]
    print('256/256 native JAM tiles PASS')
    e = [vector(rng.randrange(-8,9)/8 for _ in range(SITES)) for _ in range(3)]
    h = [vector(rng.randrange(-8,9)/8 for _ in range(SITES)) for _ in range(3)]
    h1 = update(fn, h, e, -0.25, True)
    e1 = update(fn, e, h1, 0.25, False)
    assert div(h1, True) == div(h, True)
    assert div(e1, False) == div(e, False)
    assert all(math.isfinite(x) for a in e1+h1 for x in a)
    print('36^3 periodic field: one full tik, both discrete divergence invariants PASS')
    e = [vector(0 for _ in range(SITES)), vector(math.sin(2*math.pi*(i%N)/N) for i in range(SITES)), vector(0 for _ in range(SITES))]
    h = [vector(0 for _ in range(SITES)) for _ in range(3)]
    h1 = update(fn, h, e, -0.25, True)
    e1 = update(fn, e, h1, 0.25, False)
    for i,j in enumerate(neighbors(0,1)):
        assert h1[2][i] == -0.25*(e[1][j]-e[1][i])
    for i,j in enumerate(neighbors(0,-1)):
        assert e1[1][i] == e[1][i]-0.25*(h1[2][i]-h1[2][j])
    assert not any(h1[0]) and not any(h1[1]) and not any(e1[0]) and not any(e1[2])
    print('Plane-wave polarization and signed curl PASS')


if __name__ == '__main__':
    if not __debug__:
        raise SystemExit('run verification without Python -O')
    fn, close = native()
    try:
        verify(fn)
    finally:
        close()
