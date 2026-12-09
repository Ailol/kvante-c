# TIMD 0C [Σ · ≡]

timd[kore[couplings[phibres]]]

Kvante opcode stream 0C 00. Native x86-64 scalar kernel, 137 bytes.
One Dark7 pointer chain is resolved through Ask (four dereferences) and
Eksek (three further dereferences). One 512-byte Kore; two 256-byte and
four 128-byte alias views. Supercell prepares/commits the masked XOR
residual from a supplied candidate. The kernel does not calculate the
candidate itself.

Run the rebuilt kvante ~ timd/timd.kv for Korrekt. A 3080-byte context
file can optionally follow the .kv filename: six contiguous 512-byte
little-endian planes w, v, known, candidate_known, field, admitted, then
one uint64 pulse (0 or 1). Prints four Phibre lines of retained result
followed by four Phibre lines of exact event. The admitted plane in
this fixture is caller-supplied test data, not authenticated authority.
Native context has seven live process pointers (Dark7, v, known,
candidate_known, field, admitted, event), then uint64 pulse.
All planes must be disjoint except intentional nested Kore views.
Only the host may construct the live pointers. Single-writer execution;
no concurrent read or atomic full-register publication guarantee.

Linux test: 256 formations, 768 pulse cases, 49,152 word cases,
64 nested-view address comparisons, inverse and independent bit oracle.
Opcode 03 smoke test and emitted bytes comparison passed.
Windows cross-built, not executed. No compiler, Python, Node or
WebAssembly needed to run the prebuilt test. Development assembly and
existing freestanding runner still use the existing toolchain.
No new language or separate execution engine. Current installed release
not updated. Optical format, carry propagation, decay, Gaussian candidate
generation, SuperNit, and native frontend publication remain separate work.
