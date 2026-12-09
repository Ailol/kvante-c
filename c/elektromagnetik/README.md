# Elektromagnetik · JAM [≡]

    p = w + k * ((ap - am) - (bp - bm))

JAM combines the retained field and the signed curl contribution. It is
arithmetic superposition, not bit switching or external signal interference.
The original Supercell remains available for bit-exact event recording.

KvHot3 (***) / KvDark7 (*******) refer to the existing live-handle formation.
jam.h specifies sixteen binary64 lanes encoded within the existing Kv1024.
jam.op is the hand-encoded 86-byte x86-64 AVX SIMD realization, without
a compiler or an external WebAssembly runtime. jam.hex is the same byte stream.

Live context at RCX: seven 64-bit pointers in order out,w,ap,am,bp,bm,k.
Each points to 128 readable bytes (out writable); output disjoint from inputs.
Four 256-bit chunks per call. Round-to-nearest, no fused multiply-add assumed.
Linux test host supplies the three-byte SysV-to-MS register adapter.
No serialized host pointers or unchecked external machine code.

## Matriks

One 36^3 logical grid, 36 stacked and 36 standing plane views.
Normalized lossless material, periodic boundaries, dx=dy=dz=1,
epsilon=mu=1, dt=1/4. Forward curl for H, backward curl for E.
H advances by half-step-staggered update before the E update.
The numerical tik is dimensionless in this test, not measured CPU time.

    H_new = H_old - dt curl_forward(E_old)
    E_new = E_old + dt curl_backward(H_new)

## Verify

From repository root, Python 3 standard library only for the test host:

    python c/elektromagnetik/verify.py

Linux x86-64 AVX2 local execution: 256 native tiles, one periodic-grid
tik preserving both discrete divergence invariants, and plane-wave
polarization/sign checks passed. Windows host included but not yet tested.
This is a single-step verification, not a full convergence or stability study.
No new CLI opcode has been wired into the shipped Kvante executable.
The C interface has not been compiled; the raw kernel was tested directly.
The original Kvante C header and engine are unchanged.
