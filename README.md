# Kvante Nano · Combinit [= · ~ · ≡ · ∿]

**Signal → Quant → Pheel.** A small native byte-stream execution substrate, with the original C vector and pointer-depth core preserved. One polyglot installer, two native hosts, and one exact export/replay path.

![Signal, Quant and Pheel](docs/svg/formation.svg)

## Enter

| Host | Install and run |
| --- | --- |
| Windows x64 / PowerShell | `.\install.bat` |
| Linux x86-64 / shell | `sh ./install.bat` |

The Batch/shell polyglot installs the Windows PE from `install.hex`, or copies the Linux ELF `kvante`, to the user's `.local/bin`. With no arguments it reads `showcase.c`; otherwise it forwards the supplied arguments. Reopen the terminal if PATH has not refreshed.

![Native host levels](docs/svg/hosts.svg)

```sh
kvante sample.kv
kvante -o sample.phile sample.kv
kvante sample.phile
```

| Mode | Formation |
| --- | --- |
| `kvante input` | Signal → Quant → Pheel |
| `kvante -o out.phile input` | Signal → Quant → exact bytes; no execution |
| `kvante out.phile` | Validate → Pheel; no re-lowering |

Export refuses to overwrite an existing file. The runner caps source at 4095 bytes and native output at 16381 bytes. Memory is writable during copying, then executable (RW → RX). AVX2 and OS AVX-state support are required for nontrivial execution. No compiler or libc is needed at runtime. Only Linux x86-64 and Windows x64 binaries are included.

## Levels · pointer formation

![Pointer depth levels](docs/svg/depths.svg)

| Handle | Type | Function |
| --- | --- | --- |
| Dark7 | `Kv1024 *******` | `DtermDark7(d) = d` |
| Cell5 | `Kv1024 *****` | `DtermCell5(d) = **d` |
| Hot3 | `Kv1024 ***` | `DtermAsk3(d) = ****d` |
| Vektor | `Kv1024` | `DtermEksek3(h) = ***h` |

These are C pointer depths, not hardware pipeline stages. `KvLet` forms the original chain; the header is unchanged.

## Levels · vector formation

![Logical vector widths](docs/svg/widths.svg)

| Level | Width | Lanes |
| --- | ---: | ---: |
| Kv1024 | 128 bytes | 16 × u64 |
| Kv2048 | 256 bytes | 32 × u64 |
| Kv4096 | 512 bytes | 64 × u64 |

The C vector types describe logical widths. AVX2 exposes 256-bit YMM registers, not native 1024/2048/4096-bit registers. The original showcase's 1×/8×/32×/128× tier figures are illustrative labels, not independently measured speedups.

## Operations · original core

| Opcode | Name | Reference behavior |
| --- | --- | --- |
| 00 | End | Terminator |
| 01 | Ask3 | Resolve depth 3 |
| 02 | Dark7 | Preserve depth 7 |
| 03 | Delta | `(a ^ b) & k` |
| 04 | Fbit | `(v ^ e) & m` |
| 05 | Nit | `(a OR b) & c` |
| 06 | Rol | 64-bit lane rotate left |
| 07 | Ror | 64-bit lane rotate right |
| 08 | Phold | Masked lane-neighbor XOR accumulation |
| 09 | Wave | `(x ^ y) ^ ((x & y) << 1)`, with rotated y |

The original header also defines `DtermBop1080`, carry walking, and `DtermKvcEmitDual` (native x86-64 and WATM instruction fragments). These fragments are not independently runnable full WebAssembly modules. The standalone compiler source and header have distinct opcode coverage.

**Current realization boundary:** the installed runner does **not** yet dispatch these semantic operations. It preserves the original runner's simple mapping: each nonzero input byte before the first NUL emits `C5 FD EF C0` (VPXOR YMM0,YMM0,YMM0), then `C3` (RET). The C files are reference source, not compiled as C by this executable. The Windows legacy showcase banner is not emitted by Combinit. This boundary deliberately keeps runner work separate from register and opcode design.

## Verify [≡]

`sample.kv`: `06 09 03 00` → 13 native bytes:

```text
C5 FD EF C0 C5 FD EF C0 C5 FD EF C0 C3
```

Linux:
```sh
sh tests/test-phile.sh ./kvante
clang -O2 -mavx2 tests/test_sim.c -o /tmp/kvante-core-test
/tmp/kvante-core-test
```

Windows:
```powershell
& "$env:USERPROFILE\.local\bin\kvante.exe" -o sample.phile sample.kv
Format-Hex sample.phile
& "$env:USERPROFILE\.local\bin\kvante.exe" sample.phile
"Exit: $LASTEXITCODE"
```

Use a fresh output filename on subsequent exports. The Linux runner regression checks direct execution, exact bytes, replay, determinism, overwrite protection, malformed/missing input and size limits. Linux install/export/replay and the compiled C reference test were exercised; the user verified the Windows 13-byte export on the identical binary. Windows installer/replay still require runtime confirmation.

Exit codes: 0 success, 1 write failure, 2 invalid arguments, 3 invalid/missing input, 4 CPU or executable memory unavailable.

## Structure

```text
kvante-c/
├── install.bat         # Batch + POSIX shell polyglot
├── install.hex         # Windows PE as hex
├── kvante              # Linux ELF
├── kvante.h            # Original SIMD + pointer core
├── compiler/           # Original emitter source
├── runner/             # Native CLI boundary and rebuild
├── examples/           # Original reference programs
├── tests/              # C reference + phile regression
├── benchmarks/         # Original benchmark sources
├── legacy/             # Original binary pair and installer
├── docs/svg/           # Formation, hosts, depths, widths
├── COMBINIT.md         # Integration notes
└── kvante.zip          # Distribution
```

Rebuild native artifacts with `sh runner/build.sh` (developer tooling: Clang, LLD and Python for hex serialization). The original compiler and core are retained. The old installer expects its original relative showcase file; legacy files are archived for inspection, not the recommended install path.

**Preserve the core. Verify the boundary. Combinit.**
