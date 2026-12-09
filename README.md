<div align="center">
<img width="1831" height="859" alt="Neon Nano Scale Interface (1)" src="https://github.com/user-attachments/assets/0da5f774-10a9-4e43-a2d4-944a9094a938" />


<br/>

<img width="2172" height="724" alt="Nano Supercell Logic Schematic (1)" src="https://github.com/user-attachments/assets/6c3c6e21-c7ac-4f9a-bbd5-e9897290f382" />

# nano pulse

**Elektrikal · и** · native opcodes · x86-64 · AVX2

![Signal · Elektrikal · Quant · Pheel · Tiks](docs/svg/formation.svg)

| Command | Formation |
| --- | --- |
| `kvante -` | File execution |
| `infer ~` | Semantic inference |

## Start [≡]

Windows x64 / Linux x86-64 · no runtime compiler. [Native release: gp/phile](https://github.com/Ailol/kvante-c/tree/gp/phile); main retains the original binaries.

**Windows**
```powershell
git clone -b gp/phile https://github.com/Ailol/kvante-c.git; cd kvante-c
```

```powershell
.\nano-pulse.bat
```

**Linux**
```sh
git clone -b gp/phile https://github.com/Ailol/kvante-c.git && cd kvante-c
```

```sh
sh ./nano-pulse.bat
```

Nano Pulse installs to `.local/bin` and runs the bundled sample. Reopen the terminal for PATH.

![Mikro startup](docs/svg/hosts.svg)

## Run

```sh
kvante - sample.kv
infer ~ sample.kv
```

`infer -` is equivalent to `infer ~`; `wave '~'` remains compatible.

## Mikro · Nit · Pheel

`05` · `(a OR b) AND mask` · 1024 bits · 54 native bytes

| Pheel | Projection |
| :---: | :---: |
| Hot Nit kernel | 0.01–0.10 µs |
| Nano | 10–100 ns |
| Pico | 10,000–100,000 ps |

<sub>Unmeasured engineering budget: 30–300 cycles at an assumed 3 GHz. One resident 128-byte vector result, including the kernel call; excludes opcode emission, mapping, file I/O, process startup and printing. Not a benchmark or a guaranteed latency.</sub>

## Tiks

```sh
kvante --tiks nano 316425
kvante --tiks pico 316425
```

`31642500 ns` · `31642500000 ps`

## Verify [≡]

```sh
sh tests/test-phile.sh ./kvante && python3 tests/test-elektrikal.py ./kvante && sh tests/test-routes.sh ./kvante
```

Expected inference: `D7D7D7D7D7D7D7D7` + 15 × `2727272727272726`.

Linux regression requires Python 3. File execution retains its legacy mapping; inference executes deterministic vector operations. Tiks converts 100 ns ticks, not measured latency.

[Reference](https://github.com/Ailol/kvante-c/blob/gp/phile/REFERENCE.md) · [Release source](https://github.com/Ailol/kvante-c/tree/gp/phile)

**Respect the scales. Respect the senses.**

<img width="30%" alt="Neon NANO DIVISION Emblem" src="https://github.com/user-attachments/assets/79d883e3-c410-4d0b-8511-64b078fc2ed3" />

</div>
