# Elektrikal · Tiks [≡]

19 raw x86-64 bytes, emitting 9 raw x86-64 bytes.

```hex
C6 02 B9 89 4A 01 C7 42 05 48 F7 E1 C3 B8 09 00 00 00 C3
```

Emitter contract: ECX = unsigned 32-bit scale; RDX = pointer to at least nine writable bytes; EAX = emitted length (9) on return. No allocation, syscall, external dependency or stack frame. This is an explicit register contract, matching the Windows x64 argument registers for two integer arguments. Linux SysV callers need an adapter.

Emitted contract: RAX = unsigned 64-bit ticks; output RDX:RAX = exact unsigned 128-bit product. RCX is clobbered. The caller must check RDX for overflow if retaining only the low 64 bits. The emitted block returns directly to the caller.

| Scale | .NET 100 ns ticks | Output |
|---|---:|---|
| Nano | 100 | B9 64 00 00 00 48 F7 E1 C3 |
| Pico | 100000 | B9 A0 86 01 00 48 F7 E1 C3 |

Native x86-64 Linux test: 5 scale cases with exact-byte and surrounding-buffer guard checks; 30 unsigned products, including 64-bit overflow cases, matched the mathematical reference. Test used an external ABI adapter, not part of the emitter. Windows runtime not tested for this fragment.

This is a single-operation specialized emitter, not a general C compiler or physical electrical compiler. It does not measure time; it converts .NET tick values. TSC requires calibrated frequency. No runner, existing opcode bus or core register definitions changed. The current CLI's .phile validator does not accept these fragments; integration and distribution rebuild are separate.
