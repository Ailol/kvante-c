#!/bin/sh
set -e
D="$(cd "$(dirname "$0")" && pwd)"
K="${KVANTE:-$D/../kvante}"
echo "Running 1,000,000 x (1024b Wave + 1024b Delta + 4096b Bop1080) on silicon..."
TIMEFORMAT="Elapsed: %3Rs"
time "$K" "$D/bench_simd.c"
