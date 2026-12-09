#!/bin/sh
set -eu
K=${1:-./kvante}
case "$K" in /*) ;; *) K="$PWD/$K";; esac
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT HUP INT TERM
printf '\006\011\003\000' > "$T/sample.kv"
cd "$T"
"$K" -
"$K" - sample.kv
"$K" - -o sample.phile sample.kv
"$K" - sample.phile
[ "$(wc -c < sample.phile)" -eq 13 ]
cp "$K" wave
chmod 755 wave
./wave '~' sample.kv > actual
./wave '~' > default
"$K" --elektrikal sample.kv > legacy
cmp actual default
cmp actual legacy
{ printf D7D7D7D7D7D7D7D7; i=0; while [ "$i" -lt 15 ]; do printf ' 2727272727272726'; i=$((i+1)); done; printf '\n'; } > expected
cmp actual expected
[ "$("$K" --tiks nano 316425)" = "31642500 ns" ]
[ "$("$K" --tiks pico 316425)" = "31642500000 ps" ]
printf 'PASS: Kvante file route; Wave semantic route; exact output; Tiks\n'
