# KATM · TIMD · tensik interaktional mol decayer [Σ · ≡]

TIMD (tensik interaktional mol decayer) is Kvante's proposed interaction-native
counterpart to the SIMD execution model. Tik interaction remains its semantic
role; TIMT denotes the transition layer. TIMD is not yet an independent hardware
instruction set or a validated physical molecular-decay model. KATM is the
simulation reference. No SIMD instructions are used in this fixture.
One retained Kore, nested 4096 / 2048 / 1024 views. No periodic activation.

Run node timd/korrekt.cjs from repository root for development verification.
Node is not a new Kvante runtime dependency. The 146-byte scalar simulation module uses standard WebAssembly bytecode.
The .katm source is its readable representation, not an independently
implemented instruction format or a separately assembled source.
The previously committed hex omitted one parameter-type byte; katm.hex
restores the verified fixture. The bytecode was executed
in Node v22.16.0 and passed 16,583 assertions after renaming. The fixture checks bitwise
commit against an independent per-bit oracle, carry grouping/identity,
view aliasing, unknown/denied bits, cancellation and no/invalid pulse.
It is not a complete 4096-bit atomic commit, native runner, physical optics
simulation, or benchmark of a whole tik. No existing installer modified.

Carry is ordered: A then B = (gB | (pB & gA), pB & pA).
Identity (0, all ones). Carries require explicit lane alignment; a
segment-wide arithmetic carry needs its own boundary extraction.
Associativity does not imply commutativity or automatic parallel scheduling.
Knownness and trusted host authorization are separate masks. The fixture
does not authenticate the caller or update knownness. SuperNit exports net
XOR and OR activity, not a complete history or a security verdict.

phormulas.yml preserves F01–F50, including the missing F49. It is a
declarative catalogue, not an evaluated expression language. Each formula
has its own numeric or logical type. All physical inputs must be finite,
positive where required; reject singular denominators and invalid domains
(e.g. E<m or p=0 for de Broglie wavelength). F09 is for uniform one-sided
Lambertian emission, F15 is the incoherent symmetric slab approximation.
F08 is monochromatic flux, F17–19 illustrative overlapping band definitions
in nm with half-open intervals. F20 is illustrative, not physical conversion.
F21–23 use total/rest energy in eV with momentum in eV/c. F27 assumes coherent
scalar phasors. F31–48 are computational model operators, not validated
particle physics; positive reference scales, nonnegative damping, nonnegative
amplitudes, and nonnegative Gaussian weights summing to one. Carry gain and
weight convert Boolean carry to dimensionally appropriate parameters.
F36/F46 modify presentation only, not measured light or a passive optical
energy budget. F44 is an NA proxy, not measured confinement.
F10 is logical Nit; physical luminance remains a separate l'bit integral.
F50 expected_event must come from an independent oracle.
No claim that Supercell alone evaluates arbitrary algorithms: the candidate
operator must be defined and verified before the commit primitive.
Triad channels, numerical candidate binding and native integration remain open.

Model composition target: trained weight payload at most 1% of the complete
serialized model representation (weights, executable structure, retained
state, metadata and other required model data). This is a design hypothesis,
not a measured result; report actual sizes and independent quality tests.

KATM ≡ tik. The root c/ reference tree has moved to legacy/c/.
The existing opcode runner and compiler are reused, not replaced.
