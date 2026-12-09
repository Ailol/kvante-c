# Matriks · Elektromagnetik [≡]

36 stacked planes · 36 standing planes · one Kvante C substrate.

## Formation

Proposed shared logical 36 × 36 × 36 lattice, not two duplicated volumes:
horizontal plane z: M[x,y,z]; standing plane x: M[x,y,z].
1296 intersections are shared lines; 46,656 coordinate sites.
This indexing convention is a design choice, not a physical geometry measurement.

index(x,y,z) = x + 36*y + 1296*z, each coordinate in [0,35].

## Electromagnetik

Maxwell in SI units:

    div D = rho
    div B = 0
    curl E = -dB/dt
    curl H = J + dD/dt

For a linear isotropic nondispersive medium:

    D = epsilon E
    B = mu H
    J = J_source + sigma E

Source-free lossless specialization, constant positive epsilon and mu:

    H(t+dt/2) = H(t-dt/2) - (dt/mu) curl_h E(t)
    E(t+dt)   = E(t) + (dt/epsilon) curl_h H(t+dt/2)

Use a staggered Yee grid and consistent discrete curls, with explicit initial
conditions and boundary conditions before execution. Uniform-grid CFL limit:

    c_medium = 1/sqrt(epsilon*mu)
    dt <= 1/(c_medium*sqrt(dx^-2 + dy^-2 + dz^-2))

This is a proposed numerical model, not an assertion that digital XOR gates
simulate electromagnetic propagation directly. Physical spacing, material,
boundary conditions and numerical representation are not yet selected.

## Tik · propose → realize

    incoming = encode(numerical_candidate)
    event    = (retained ^ incoming) & field
    next     = retained ^ event
    retained = next ^ event

The last expression describes reversal given the retained event, not a
second physical time update.

Reuse c/supercell.h with KvHot3 (***) and KvDark7 (*******) resolution.
Existing Elektrikal Delta 03 can form the event, followed by Delta with a
full mask to realize it. Logical Kv1024 fields contain sixteen 64-bit lanes.
Tiks converts supplied 100 ns counts; it does not establish a physical
simulation time step, CPU frequency or hardware clock.

No new WATM runtime, compiler, or duplicate Supercell. The numerical curl,
addition, scaling and encoding stages still need implementation and testing;
the current bitwise opcode bus alone does not execute Maxwell's equations.

References:
- https://mfem.org/electromagnetics/
- https://docs.openems.de/en/latest/concepts/mesh.html
