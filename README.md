# Kvante Nano (`[= · ~ · ≡ · ∿]`)

Freestanding, zero-compiler (`no gcc`, `no clang`, `no libc`) **1024 / 2048 / 4096-bit SIMD & pointer-depth execution substrate** with dual x86-64 + WebAssembly (`WATM`) opcode emission and **one-command unison self-install + self-run across Windows, Linux, macOS, and BSD**.

---

## One-Command Unison Self-Install & Self-Run (All OS)

`install.bat` is a **polyglot Batch + POSIX shell launcher** (`: << 'CMDBLOCK'`): Windows executes the top block (`certutil -decodehex install.hex` $	o$ `kvante.exe`), while Linux/macOS/BSD `sh`/`bash`/`zsh` execute the bottom block (`kvante` ELF64), both installing to `~/.local/bin` and running `showcase.c` immediately:

```sh
# Windows (CMD / PowerShell / Double-Click) & Linux / macOS / BSD:
./install.bat
```

Once installed in `~/.local/bin`, run any file from any terminal on any OS:
```sh
kvante showcase.c
kvante main.c
kvante sample.kv
```

---

## 2.5-Tier Performance Comparison (`showcase.c`)

| Tier | Architecture | Width | Relative Speed | Ops per 1024 Bits |
| :--- | :--- | :--- | :--- | :--- |
| **Tier-1.0** | Standard Scalar C (`64b` loop) | 64-bit | `1x` | 16 scalar ops |
| **Tier-2.0** | WATM SIMD (`v128`) | 128-bit | `8x` | 8 vector ops |
| **Tier-2.5** | **Kvante Bridge (`~` Wave + `1080°` Bop)** | **1024-bit** | **`32x`** | **1 SIMD op** |
| **Tier-Q** | **Kvante Carrier (`***` Autoexec)** | **4096-bit** | **`128x`** | **1 SIMD op** |

---

## Repository Layout

```text
kvante-nano/
├── kvante.h                  # 21-line headerless 1024/2048/4096b SIMD + opcode core
├── kvante                    # 278-byte zero-compiler x86-64 Linux ELF64 JIT runner
├── install.bat               # Unison polyglot self-install + self-run (Windows + Linux/macOS/BSD)
├── install.hex               # Pure hex Windows x86-64 PE32+ binary image
├── showcase.c                # WATM -> C -> Kvante 2.5-tier lookup-table benchmark & showcase
├── main.c                    # Minimal 1024-bit KvLet + Wave + Delta entry
├── sample.kv                 # 4-byte raw opcode stream (06 09 03 00)
├── tests/
│   ├── test_sim.c            # 7-star indirection, 1080° bop, SIMD gates & WATM parity tests
│   ├── test_op.kv            # Full 0x06..0x09 opcode bus sequence
│   └── run_tests.sh          # Zero-compiler silicon test runner
├── benchmarks/
│   ├── bench_simd.c          # 1M-iteration rdtsc benchmark (1024b Wave/Delta + 4096b Bop1080)
│   └── run_bench.sh          # Throughput benchmark runner
└── examples/
    ├── wave_interference.c   # 1024-bit wave superposition & 1080° phase twist
    ├── carry_phold.c         # Branchless helical carry-walk & 2nd-degree phold stream
    └── pipeline.kv           # 6-byte chained silicon opcode pipeline
```

## Phile mode (runner boundary)

```sh
kvante sample.kv
kvante -o sample.phile sample.kv
kvante sample.phile
```

The original runner's byte mapping is retained: each nonzero input byte until the first NUL emits `c5 fd ef c0` (vpxor ymm0, ymm0, ymm0), followed by `c3` (ret). This is a byte-stream execution demonstration, **not a C compiler or a semantic Kvante opcode implementation**. The tier table above is illustrative, not measured throughput. The replacement runner does not print the previous Windows hardcoded showcase banner.

Export writes only the native bytes, without executing them or overwriting an existing file. Replay validates the existing emitter's instruction sequence, then runs the exact bytes without lowering. Execution uses RW memory followed by RX, not permanent RWX. Input is bounded at 4095 bytes; output at 16381 bytes. x86-64 Linux and Windows only; AVX2 plus OS AVX state support is required for nonempty instruction streams. No runtime compiler or libc is needed. Build tooling (Clang/LLD and Python for hex serialization) is only used to regenerate distributions. The earlier macOS/BSD support claim is not established by an ELF/PE binary pair.

Exit codes: 0 success, 1 write failure, 2 bad arguments, 3 invalid/missing input, 4 executable memory/CPU unavailable. A partial output may remain after an I/O error. Rebuild: `sh runner/build.sh`. Verify on Linux: `sh tests/test-phile.sh`. Windows binary is cross-built; runtime verification remains pending.
