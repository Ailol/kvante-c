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

    python legacy/c/elektromagnetik/verify.py

Linux x86-64 AVX2 local execution: 256 native tiles, one periodic-grid
tik preserving both discrete divergence invariants, and plane-wave
polarization/sign checks passed. Windows x64 verification confirmed by the user's terminal: all three test groups passed.
This is a single-step verification, not a full convergence or stability study.
No new CLI opcode has been wired into the shipped Kvante executable.
The C interface has not been compiled; the raw kernel was tested directly.
The original Kvante C header and engine are unchanged.

## Pheel · native elapsed time

Development benchmark: `python3 legacy/c/elektromagnetik/bench.py` on Linux x86-64.
The test host prepares contexts and measures one call around a hand-encoded native batch. No per-tile Python call, allocation, printing, or neighbor construction in the measured interval.

AMD EPYC 9V74, 15 samples per case, medians:
- One repeated resident tile (100,000 native calls): 8.23 ns/tile.
- 17,496 distinct prepared tiles: 215,629 ns/batch, 12.32 ns/tile.

Independent repeat in the Linux container (same CPU model, 15 samples): 11.99 ns/tile for the repeated resident tile, 331,250 ns/batch (18.93 ns/tile) for the 17,496 distinct tiles. Host load and memory locality affect elapsed time.

A full 36^3 grid has 46,656 sites and six updated components: 279,936 values, 17,496 logical 1024-bit tiles. The batch is a workload-sized JAM arithmetic proxy, not a full electromagnetic tik. It omits neighbor gathering, boundary handling, H-to-E dependencies, and state/event publication.

Engineering targets, not verified on the user's CPU:
- resident tile: 10–30 ns
- prepared arithmetic batch: 0.2–0.5 ms
- complete native grid tik: 0.5–2 ms (500–2,000 tiks/s); optimize toward 0.3 ms.

## Kvante / Infer boundary

Desired architecture: Kvante emits the native JAM formation; Infer advances the Matriks on a requested tik. Finite SIMD batches, no polling clock or Python in the intended runtime path. Physical CPUs still use hardware clocks. The existing shipped CLI has no JAM opcode or grid scheduler; do not run the legacy file route expecting a JAM computation. Integration requires a validated live context, native neighbor scheduling, an extended opcode/command route and new verified Windows/Linux binaries. No such integration is claimed by this benchmark.

## Tik · register [≡]

One requested tik advances the entire Matriks register: all 36 stacked and
36 standing plane views of the shared 36^3 lattice. They are not 72 independent
time steps or duplicated fields. One magnetic update followed by one electric
update forms a complete numerical tik. Publish the register only after both
stages finish; intermediate SIMD tiles are not independent committed tiks.
Use an old/new state boundary so that neighbors are read from the appropriate
stage. No fixed CPU-cycle count is part of this contract.

Proposed CLI (not implemented in the shipped binary):

    kvante --emit jam jam.op
    infer ~ matriks.kv

The first forms the kernel; the second would advance the complete register by
one tik. Existing CLI accepts only numeric emitter IDs and the original
semantic stream; these commands must not be advertised as working until the
native extension is installed and verified.

## Makro · persistent screen formation [≡]

Makro is the persistent visible state, continuously eligible for event-driven
updates. Mikro JAM combines the numerical signals. Nano realizes the SIMD
operations. Infer resolves pending dependencies and commits one coherent
register transition per logical tik, across both plane orientations.

No application-level frame loop is part of this contract. Input changes and
explicit time-advance events request inference; unchanged presentation regions
need not be redrawn. Evolving electromagnetic fields still require successive
numerical updates, and their dependency closure may include the entire grid.
Use complete H/E stage boundaries before publishing the new state. A logical
register commit is not a guarantee of simultaneous electrical switching.

A display projection can consume the latest coherent state independently.
Physical display controllers retain their own scanout/refresh constraints;
the numerical lattice is not itself a pixel framebuffer. A screen mapping
and event scheduler remain to be implemented. No rendered FPS equivalence,
clockless hardware, or continuous physical output is claimed.

The 0.3 ms engineering target describes a complete numerical register
transition, not display refresh. Kvante and Infer remain the intended native
entry points, without a new runtime or an application redraw loop.

## Piksel · JAM angle [~]

    retained [≡] = (x,y)
    manipulate [~] = theta
    projection [=] = (cos(theta)*x - sin(theta)*y,
                      cos(theta)*y + sin(theta)*x)

The retained source is immutable for the duration of projection. Coefficients
c and s are per-lane binary64 cos(theta) and sin(theta); callers supply them.
Angle changes do not rewrite source data. Infer derives a new projection
directly from the retained source, rather than rotating the previous visible
result. This prevents cumulative projection drift. With unit rotation
coefficients, the mathematical norm is preserved; floating-point inverse
recovery is approximate. Exact restoration is obtained from the retained
source, not by claiming lossless rasterization.

[projection.h](projection.h) supplies the Hot3/Dark7 C contract for the
pair of transformed fields. The executable development test reuses four
calls to the existing 86-byte JAM kernel per tile (two products and two
accumulations), without introducing a new compiler, runtime or opcode.
Both results are distinct from the input storage. These pairs can represent
2D coordinates or complex signal components. They are not yet a pixel/color
format or a screen mapping.

    python legacy/c/elektromagnetik/projection.py

Linux native verification: 260/260 projection tiles (256 random per-lane
angle tiles, four cardinal rotations), and all 46,656 sites of the 36^3
register passed. Checks: scalar rotation agreement, norm, inverse tolerance
2e-12 relative/absolute, byte-for-byte input retention, deterministic
reprojection. No measured projection throughput or native CLI integration
claimed. Python remains development verification only. The C header has
not been compiled and Windows projection verification is outstanding.
