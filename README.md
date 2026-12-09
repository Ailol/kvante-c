<div align="center">
<img width="1890" height="832" alt="Nano Expression — GCD Dedication (2)" src="https://github.com/user-attachments/assets/2ca33362-1c93-418a-ad18-6bdcc3af67f4" />
</div>


##  the elektrikal kompiler 
**Native opcode formation · file execution · semantic inference**

**Version · и** — `kvante` & `wave`.

| Formation | Version | Responsibility |
| --- | :---: | --- |
| `kvante -` | **и** | File execution |
| `wave ~` | **и** | Semantic inference |

`и` (Cyrillic U+0438) is the shared version designation for both commands, not a command-line argument.

```text
[= · ~ · ≡ · ∿]
```

![Formation — Signal, Elektrikal, Quant, Pheel and Tiks](docs/svg/formation.svg)

Kvante is an x86-64 native execution substrate with a preserved C vector core, a raw machine-code emitter and an explicit semantic opcode bus. The polyglot installer provides two commands sharing one native engine: **kvante -** for file execution and **wave ~** for deterministic semantic inference.

**Release track:** the native Combinit / Elektrikal upgrade lives on [`gp/phile`](https://github.com/Ailol/kvante-c/tree/gp/phile). The commands below use that branch. This `main` branch retains the original implementation; its executable artifacts have not been replaced.

![Native host formation](docs/svg/hosts.svg)


## Install

**Requirements:** Windows x64 or Linux x86-64; AVX2 and OS AVX-state support for the sample and SIMD operations. No compiler or libc is needed at runtime. Git is needed to clone; the Windows installer uses the OS's certutil and PowerShell. macOS/BSD/ARM binaries are not included.

Windows PowerShell — fresh checkout:

```powershell
git clone -b gp/phile https://github.com/Ailol/kvante-c.git; if ($?) { Set-Location kvante-c; .\install.bat }
```

Linux — fresh checkout:

```sh
git clone -b gp/phile https://github.com/Ailol/kvante-c.git && cd kvante-c && sh ./install.bat
```

Already cloned and on gp/phile? Update and install:

```powershell
git pull --ff-only origin gp/phile; if ($?) { .\install.bat }
```

```sh
git pull --ff-only origin gp/phile && sh ./install.bat
```

The installer installs kvante and wave to the user's .local/bin. Both are copies of the same native binary. Reopen the terminal if needed, or refresh PATH in your current shell:

```powershell
$env:Path = "$env:USERPROFILE\.local\bin;$env:Path"
```

```sh
export PATH="$HOME/.local/bin:$PATH"
```

## Run · two commands

| Command | Behavior |
| --- | --- |
| **kvante - sample.kv** | Legacy byte-stream lowering and native execution |
| **kvante - -o sample.phile sample.kv** | Export exact legacy native bytes; do not execute |
| **kvante - sample.phile** | Validate and replay saved legacy bytes |
| **wave '~' sample.kv** | Infer: execute semantic opcodes and print 16 result lanes |
| wave '~' sample.kv context.bin | Infer with supplied data and phase |
| kvante --emit 09 wave.op | Emit raw native Wave kernel |
| kvante --tiks nano 316425 | Convert 100 ns ticks to nanoseconds |
| kvante --tiks pico 316425 | Convert 100 ns ticks to picoseconds |

Bare kvante - and wave '~' both use sample.kv in the current directory. Quote ~ on Linux (and portably on PowerShell) to prevent home-directory expansion. The original commands kvante input, kvante -o, kvante --elektrikal remain compatible. The two names select the same engine; the punctuation selects the route.

## Test [≡]

**Semantic sample** (both hosts):

```sh
wave '~' sample.kv
```

Expected: D7D7D7D7D7D7D7D7 followed by fifteen copies of 2727272727272726. Sample bus: 06 09 03 00 (Rol → Wave → Delta → End). Rol mutates lane zero only.

![Sample result: 1024-bit semantic realization](docs/svg/lanes.svg)

**Windows — export and replay, fresh output path:**

```powershell
$p = "sample-$([guid]::NewGuid()).phile"; kvante - -o $p sample.kv; if ($LASTEXITCODE -eq 0) { Format-Hex $p; kvante - $p; "Exit: $LASTEXITCODE" }
```

Expected: 13 bytes (C5 FD EF C0 repeated three times, then C3); exit 0.

**Linux — regression, semantic reference and both routes:**

```sh
sh tests/test-phile.sh ./kvante && python3 tests/test-elektrikal.py ./kvante && sh tests/test-routes.sh ./kvante
```

Python 3 is a developer-test dependency only. To test the original C vector core independently:

```sh
clang -O2 -mavx2 tests/test_sim.c -o /tmp/kvante-core-test && /tmp/kvante-core-test
```

To test Tiks:

```sh
kvante --tiks nano 316425
kvante --tiks pico 316425
```

Expected: 31642500 ns and 31642500000 ps. Tiks converts supplied .NET ticks (100 ns); it is not a hardware timer. Process startup latency is not kernel throughput.

## Elektrikal · native realization

The 420-byte [semantic emitter](https://github.com/Ailol/kvante-c/blob/gp/phile/elektrikal/BUS.md) generates position-independent machine-code kernels. The 19-byte [Tiks emitter](https://github.com/Ailol/kvante-c/blob/gp/phile/elektrikal/README.md) generates a nine-byte unsigned multiply with an exact 128-bit result. The host validates input, handles I/O and memory, and maps generated code RW → RX.

| Bus | Operation | Native bytes | Contract |
| --- | --- | ---: | --- |
| 00 | End | 1 | Return |
| 01 | Ask3 | 23 | Four live-pointer dereferences |
| 02 | Dark7 | 11 | Retain live pointer |
| 03 | Delta | 54 | (a XOR b) AND mask |
| 04 | Fbit | 54 | (a XOR b) AND mask |
| 05 | Nit | 54 | (a OR b) AND mask |
| 06 | Rol | 11 | Rotate lane zero left |
| 07 | Ror | 11 | Rotate lane zero right |
| 08 | Phold | 97 | Masked neighbor XOR fold |
| 09 | Wave | 59 | Rotate b, then XOR and carry term |

The file-based inference route supports 03–09 and a final 00. Ask3 and Dark7 need live pointers and are available as native emitted kernels, not as serialized operations. Each vector result becomes A for the next operation. B and mask remain fixed; Phold folds one A vector into B. The default sample uses A=AAAAAAAAAAAAAAAA, B=0F0F0F0F0F0F0F0F, all-one mask and phase 7. Optional context: 392 bytes, little-endian, sixteen u64 A lanes, sixteen B lanes, sixteen mask lanes and one u64 phase (0–255); no pointers serialized.

## Levels

![Pointer depths](docs/svg/depths.svg)

Dark7 → Cell5 → Hot3 → Vektor describes the original C pointer chain, not physical registers. The original kvante.h remains unchanged.

![Logical vector widths](docs/svg/widths.svg)

| Type | Logical width | Lanes |
| --- | ---: | ---: |
| Kv1024 | 1024 bits | 16 × u64 |
| Kv2048 | 2048 bits | 32 × u64 |
| Kv4096 | 4096 bits | 64 × u64 |

AVX2 YMM registers hold 256 bits; logical wider vectors use multiple registers. The semantic CLI currently operates on 1024-bit vectors. The original showcase tier multipliers are illustrative, not measured speedups.

## Verification and boundaries

- Previous Linux native test: 1,280 semantic kernel cases, 50 randomized 20-operation pipelines, exact emission, malformed streams and Tiks conversion checks.
- Windows user-confirmed: earlier Combinit installer/export/replay; Elektrikal sample result and 59-byte Wave kernel.
- New two-command Linux build: install, default and explicit file execution, exact export/replay, Wave inference and Tiks conversion exercised. Updated Windows PE is cross-built, pending runtime verification.
- Default file route retains the original zero-instruction mapping; C reference source is not compiled as C by this runner. Semantic arithmetic is in Wave. WATM fragments are not complete runnable WebAssembly modules.
- Source input limit: 4095 bytes. Legacy .phile cap: 16381 bytes. Exports refuse overwrite. Raw --emit kernels require a live context ABI; they are not standalone executables or legacy .phile streams.

Exit codes: 0 success · 1 write failure · 2 invalid arguments · 3 invalid/missing input · 4 unsupported CPU/executable memory failure.

## Repository

```text
kvante-c/
├── install.bat        # Polyglot installer (kvante + wave)
├── install.hex        # Windows x64 PE image
├── install.sh         # Linux entry to same installer
├── kvante             # Linux x86-64 ELF
├── kvante.h           # Original vector core
├── elektrikal/        # Native opcode emitters and contracts
├── tiks/              # Nano/Pico opcodes
├── runner/            # Host boundary and reproducible build
├── compiler/          # Original reference emitter
├── examples/          # Reference programs
├── tests/             # Native regression and semantic verification
├── benchmarks/        # Original benchmark sources
├── legacy/            # Original artifacts
├── docs/svg/          # Formation and levels
└── kvante.zip         # Earlier distribution snapshot
```

Developer rebuild (Linux, Clang/LLD/Python 3): `sh runner/build.sh`.

For the latest source and binaries, clone `gp/phile` or use its GitHub source archive. The checked-in `kvante.zip` is an earlier snapshot; it does not include the new two-command interface.

Original Elektrikal drawing:

<img width="681" height="421" alt="Original Elektrikal drawing" src="https://github.com/user-attachments/assets/eee5ece4-e9aa-466e-9fd1-28de114d8a14" />

**[= · ~ · ≡ · ∿]**
