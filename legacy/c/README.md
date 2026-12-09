# C · Supercell [≡]

```c
KVI Kv1024 DtermSupercell1024(KvHot3 w,KvHot3 v,KvHot3 f){return ***w^((***w^***v)&***f);}
```

`KvHot3` = `***` · `KvDark7` = `*******` · original `Kv1024` formation.

Independent live handles: retained `w`, incoming `v`, field `f`. All three chains must resolve to readable 1024-bit vectors with valid lifetimes. The function returns a value; it does not write through a handle.

[Seven-to-three field](example/field.c) uses the existing `DtermAsk3` boundary. No new scalar type or second Supercell.

```text
w ─────┬───────────────────────────┐
       └─ XOR ─── AND ────────── XOR ── p
v ────────┘        │
f ─────────────────┘
```

`e = (w ^ v) & f` · `p = w ^ e` · `w = p ^ e`

Equivalent to `(w & ~f) | (v & f)`. The decorative README schematic is not a netlist; w, v and f must not be electrically shorted together.

## Field · execute

After Nano Pulse installation, from the repository root:

```sh
python legacy/c/example/field.py --verify
```

Linux: use `python3` if needed. Python 3 is only the optional example host for context serialization, native invocation and verification; no GCC, Clang or C compilation is used. On Linux an uninstalled checkout can use `python3 legacy/c/example/field.py --engine ./kvante --verify`.

```sh
python legacy/c/example/field.py AAAAAAAAAAAAAAAA 5555555555555555 0F0F0F0F0F0F0F0F
```

Expected in every lane: event `0F0F0F0F0F0F0F0F` · result `A5A5A5A5A5A5A5A5`.

## Elektrikal realization

```text
03 00  (w, v, f)    → e
03 00  (w, e, ALL)  → p
```

Two native Delta invocations with separate context values in a 392-byte context file, rewritten between calls. Each uses the existing 54-byte AVX2 kernel; the final reverse check is a third invocation. Sixteen 64-bit lanes, 128 bytes per vector, little-endian context. No serialized pointers. [C residual](example/verify.c) defines the expected zero vector for the live-handle interface. The C files specify that interface; the current native runner does not parse C text. This example is a composition of existing opcodes, not a new C compiler, fused opcode or physical-bus benchmark.

Native emitter check (Linux x86-64): 8/8 Boolean cases, 256/256 deterministic randomized 1024-bit fields and all reversal checks passed using the existing 54-byte emitted Delta kernel. The full example CLI and Windows field execution still require a fresh run.
