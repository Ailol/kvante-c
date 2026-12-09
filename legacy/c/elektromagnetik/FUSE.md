# KvJamFuse [Σ · ≡]

    kore     ≡ maks
    fabrik   ≡ latest flip
    pressure ≡ observable
    korrekt  ≡ invariant

Isolated native prototype. Existing infer, kvante.h, NTML, Nano Pulse and
Fabrik canvas unchanged. No new compiler or execution engine required at
runtime. Python/NumPy prepare coefficients and run the development harness;
the 640-byte AVX2 kernel performs the contraction and packed commit using
the existing digest-checked native loader. The hand-written assembly was
assembled with GNU as for development only; fuse.hex contains the tested
relocation-free bytes. SHA-256:
c6baac232cda82fef1b270b1c2163aa1bba9fa8050756975658177c3ffb26c4a

## Formation

Reference: [distilled-kvante Matriks](https://github.com/Ailol/distilled-kvante/blob/939d85d1c8406a44b51db1c9c7a60e37203e1b71/vektor/matriks.py).

Two original packed 128x128x128-bit source planes, 262144 bytes each.
Decode bits as -1/+1. The second feature half is decoded XOR tension,
not a second raw plane. Inverse spatial shear supplies source addresses:
y=(v-b*u) mod 128, x=(u-a*y) mod 128.

    H[v,j,k] = sum_u bipolar(X[S^-1(v,u),k]) conj(G[j,u])
    Z'[i,j,k] = sum_v (exp(i theta[i,j]) G[i,v]) H[v,j,k]
    candidate_known = abs(real(Z')) > epsilon
    candidate = (real(Z') > 0) & candidate_known
    admitted = retained_known & candidate_known & field
    event = (retained ^ candidate) & admitted
    next = retained ^ event

The original inputs remain immutable. Projected bits are not a lossless
encoding of the original tensor. Retained availability is unchanged;
unavailable retained bits remain canonical zero. The candidate-known plane
is returned separately. No source availability plane is specified by the
upstream reference (all source bits are treated as known).

## Native ABI

One call per output column, 36 calls per full tik. RCX points to sixteen
64-bit context slots, in order: source first, source second, inverse shear
byte offsets (16384 u32), horizontal conjugate coefficients (128 complex128),
vertical angle-weighted coefficients (36x128 complex128), scratch
(128 rows x 8 doubles), optional real scores, optional imaginary scores
(both 36x256 doubles or both null), retained values, retained known, field,
next (initialized to retained values), event, candidate known, epsilon
(binary64 representation inline), candidate values. Packed column planes
each 1152 bytes; event/candidate planes initially zero, all output buffers
disjoint. Four binary64 lanes per YMM, six volatile YMM registers; preserve
nonvolatile GPRs. Reuse 8192 bytes numerical scratch. Plan also stores
2654208 bytes of angle-folded coefficients, 65536 bytes address mapping,
two 73728-byte Gaussian tables, plus packed inputs/outputs and column
buffers. No full unpacked or sheared tensor; no full score field unless
diagnostics requested. This is separable tiled fusion, not zero memory
traffic or a single physical SIMD register.

## Verify

From repository root with Python 3 and NumPy:

    python legacy/c/elektromagnetik/korrekt.py

Linux x86-64 AVX2, AMD EPYC 9V74, NumPy 2.3.5: two complete fields
(663552 complex score comparisons), random and constant inputs, varying
shear, winding and phase. Maximum observed complex error 1e-15.
Tolerance 2e-12 relative/absolute. Candidate values/masks, admitted events,
reverse XOR, full/zero field, unavailable retained plane and source SHA-256
fingerprints passed. Exact bit/mask equality is established on these test
inputs, not universally proved: reassociation can alter threshold decisions
near epsilon; a boundary policy/fallback is required before live integration.
Five runs with a prebuilt plan, no score diagnostics: median 63.315 ms per
full tik (~15.794/s); a previous run measured 73.834 ms. Includes Python
column dispatch and native contraction, not coefficient setup or display.
Windows native retest outstanding. No measured speedup over the previous
Fabrik demo: it performs different work.

## Pressure

Latest is a synchronized immutable full-state mailbox, not a queue.
Consume atomically acknowledges and clears pending. Overwriting a still
pending snapshot increments dropped. Accounting:

    generated = consumed + dropped + pending

A consumer may skip intermediate events, so it reads the full state rather
than applying only the latest event to an old state. consumed is a mailbox
read, not a successful draw or physical refresh. Counts and rates per
elapsed second are measured; 240 full tiks/ns and 1000 presentation
submissions/s remain theoretical/target constants, not measurements.
Live independent Kore/Fabrik scheduling, actual draw acknowledgement,
hardware counters, thermal and integrity diagnostics are still outstanding.
Do not attribute unexplained latency to physics or security incidents
without evidence.
