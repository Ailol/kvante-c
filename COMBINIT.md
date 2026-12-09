# Signal · Quant · Pheel

One installer; Windows x64 PE from install.hex and Linux x86-64 ELF. Original uploaded core and examples are unchanged. Original binary pair and installer are retained in legacy/ for inspection (the old installer expects showcase.c alongside it).

Windows: ` .\install.bat` (without the initial space); Linux: `sh ./install.bat`. The installer forwards all arguments, e.g. `sh ./install.bat -o sample.phile sample.kv` or `.\install.bat -o sample.phile sample.kv`. Reopen the terminal if the installed executable is not on PATH.

`kvante sample.kv` executes; `kvante -o sample.phile sample.kv` exports; `kvante sample.phile` replays. No overwrite. RW -> RX. AVX2 required for nontrivial execution. The runner maps each nonzero byte up to the first NUL to VPXOR YMM0,YMM0,YMM0 then RET, not semantic C compilation or the full opcode bus. Existing benchmark/tier claims in README are not verified. No macOS/BSD native binary included. The new runner does not print the legacy Windows showcase banner. Original runner files are retained, not silently replaced in the source archive. Windows installer itself was not runtime-tested in this environment.

Linux regression: `sh tests/test-phile.sh ./kvante`. Windows export was verified by the user for the same binary image.
