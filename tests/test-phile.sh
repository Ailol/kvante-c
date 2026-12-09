#!/bin/sh
set -eu
K=${1:-./kvante}
case "$K" in /*) ;; *) K="$PWD/$K";; esac
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT HUP INT TERM
printf '\006\011\003\000' > "$T/in.kv"
printf '\305\375\357\300\305\375\357\300\305\375\357\300\303' > "$T/expected"
"$K" "$T/in.kv"
"$K" -o "$T/out.phile" "$T/in.kv"
cmp "$T/out.phile" "$T/expected"
"$K" "$T/out.phile"
"$K" -o "$T/second.phile" "$T/in.kv"
cmp "$T/out.phile" "$T/second.phile"
if "$K" -o "$T/out.phile" "$T/in.kv"; then exit 1; fi
cmp "$T/out.phile" "$T/expected"
printf '\303\303' > "$T/bad.phile"
if "$K" "$T/bad.phile"; then exit 1; fi
if "$K" "$T/missing.kv"; then exit 1; fi
if "$K" -o "$T/third.phile" "$T/out.phile"; then exit 1; fi
head -c 4095 /dev/zero | tr '\000' x > "$T/max.kv"
"$K" -o "$T/max.phile" "$T/max.kv"
[ "$(wc -c < "$T/max.phile")" -eq 16381 ]
"$K" "$T/max.phile"
printf x >> "$T/max.kv"
if "$K" -o "$T/oversize.phile" "$T/max.kv"; then exit 1; fi
printf 'PASS: direct, export, exact bytes, replay, determinism, no overwrite, malformed, missing, bounds\n'
