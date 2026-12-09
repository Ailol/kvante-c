# C · Supercell [≡]

```c
static inline uint64_t supercell(uint64_t w, uint64_t v, uint64_t f) { return w ^ ((w ^ v) & f); }
```

Retained state `w` · incoming state `v` · field mask `f`.

Three independent operands. Each selected bit takes its value from v; every other bit retains w. The field mask is a bit mask, not a hardware bus or an authorization boundary.

```text
w ─────┬───────────────────────────┐
       └─ XOR ─── AND ────────── XOR ── p
v ────────┘        │
f ─────────────────┘
```

Difference `d = w ^ v` · event `e = d & f` · result `p = w ^ e`. Retain e to recover w as `p ^ e`. The result alone is not generally reversible.

Equivalent to `(w & ~f) | (v & f)`. The original artistic schematic incorrectly joins separate nets; the C definition is authoritative. Removing XOR without reformulation fails two of eight Boolean cases.

One header-only C11 primitive for unsigned words up to 64 bits, on hosts with uint64_t. Wider fields use the same primitive per word; no macros, allocation, external libraries or special ISA required by the primitive. This is masked state replacement, not a universal implementation of every C operation.

## Field · 1024 bits

From repository root, with GCC or Clang installed:

**Windows (PowerShell, GCC)**

```powershell
gcc -std=c11 -O2 c/example/field.c -o field.exe
.\field.exe
```

**Linux**

```sh
cc -std=c11 -O2 c/example/field.c -o field
./field
```

Even lanes: AAAAAAAAAAAAAAAA → AA55AA55AA55AA55. Odd lanes remain unchanged.

## Verify [≡]

```sh
cc -std=c11 -O2 -Wall -Wextra -Werror -pedantic c/example/verify.c -o verify
./verify
```

Windows: use gcc and verify.exe; run .\verify.exe.

Expected: PASS 200704 cases; removing XOR fails 2/8 Boolean inputs.

Includes all 4096 four-bit triples and 65536 deterministic 64-bit triples, plus zero/full masks for each 64-bit triple. Checks mux equivalence, untouched bits, selected bits, retained-event reversal and idempotence. The field example and verification are hosted programs using standard C I/O, unlike the dependency-free primitive itself.

Native Kvante binaries, opcode bus and existing vector core are unchanged.
