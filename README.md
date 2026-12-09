<div align="center">
<img width="1890" height="832" alt="Nano Expression — GCD Dedication" src="https://github.com/user-attachments/assets/2ca33362-1c93-418a-ad18-6bdcc3af67f4" />
</div>

# Mikro · nano pulse

**Elektrikal · и** — native opcode formation, file execution and semantic inference.

```text
[= · ~ · ≡ · ∿]

mikro [sec]
    nano pulse
        Signal
            Elektrikal
                Quant
                    Pheel
                        Tiks
```

![Formation](docs/svg/formation.svg)

| Command | Version | Responsibility |
| --- | :---: | --- |
| `kvante -` | **и** | File execution |
| `infer ~` | **и** | Semantic inference |

## Start [≡]

Windows x64 / Linux x86-64 · AVX2 · no runtime compiler.

The current native release is on [`gp/phile`](https://github.com/Ailol/kvante-c/tree/gp/phile). Main retains the original executable artifacts.

**Windows · PowerShell**

```powershell
git clone -b gp/phile https://github.com/Ailol/kvante-c.git; if ($?) { Set-Location kvante-c; .\nano-pulse.bat }
```

**Linux**

```sh
git clone -b gp/phile https://github.com/Ailol/kvante-c.git && cd kvante-c && sh ./nano-pulse.bat
```

Nano Pulse installs both primary commands and the legacy `wave` alias in the user's `.local/bin` and runs the bundled sample through both routes. Reopen the terminal to refresh PATH. Existing `install.bat` and `install.sh` remain compatibility launchers on the release branch.

![Mikro startup](docs/svg/hosts.svg)

## Run

```sh
kvante - sample.kv
infer ~ sample.kv
```


`infer - sample.kv` is equivalent to `infer ~ sample.kv`. Bare `~` is supported even when the shell expands it to the home directory. The legacy `wave '~' sample.kv` remains available.

## Tiks

```sh
kvante --tiks nano 316425
kvante --tiks pico 316425
```

Expected: `31642500 ns` · `31642500000 ps`.

## Verify

Infer sample: `D7D7D7D7D7D7D7D7`, followed by fifteen `2727272727272726` lanes.

```sh
sh tests/test-phile.sh ./kvante && python3 tests/test-elektrikal.py ./kvante && sh tests/test-routes.sh ./kvante
```

Linux developer tests require Python 3. Native file execution retains its legacy mapping; Infer performs deterministic vector arithmetic through Wave. Tiks converts supplied ticks, not measured startup latency.

[Full technical reference](https://github.com/Ailol/kvante-c/blob/gp/phile/REFERENCE.md) · [Native release source](https://github.com/Ailol/kvante-c/tree/gp/phile)

**Respect the scales. Respect the senses.**
