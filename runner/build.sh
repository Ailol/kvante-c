#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT HUP INT TERM
clang -Os -ffreestanding -fno-builtin -fno-stack-protector -fno-pie -nostdlib -static -fuse-ld=lld -Wl,--build-id=none,-s,--no-rosegment -o "$T/kvante" runner/runner.c
printf 'LIBRARY KERNEL32.dll\nEXPORTS\n GetCommandLineW\n CreateFileW\n ReadFile\n WriteFile\n CloseHandle\n GetStdHandle\n VirtualAlloc\n VirtualProtect\n FlushInstructionCache\n GetCurrentProcess\n VirtualFree\n ExitProcess\n' > "$T/kernel32.def"
lld-link /lib /def:"$T/kernel32.def" /machine:x64 /out:"$T/kernel32.lib"
clang --target=x86_64-pc-windows-msvc -Os -ffreestanding -fno-builtin -fno-stack-protector -c runner/runner.c -o "$T/runner.obj"
lld-link /entry:entry /subsystem:console /nodefaultlib /timestamp:0 /out:"$T/kvante.exe" "$T/runner.obj" "$T/kernel32.lib"
sh tests/test-phile.sh "$T/kvante"
python3 tests/test-elektrikal.py "$T/kvante"
sh tests/test-routes.sh "$T/kvante"
cp "$T/kvante" kvante
chmod 755 kvante
python3 - "$T/kvante.exe" <<'PY'
import pathlib, sys
b = pathlib.Path(sys.argv[1]).read_bytes()
pathlib.Path('install.hex').write_text(''.join(' '.join(f'{x:02x}' for x in b[i:i+16])+'\n' for i in range(0,len(b),16)), encoding='ascii')
PY
