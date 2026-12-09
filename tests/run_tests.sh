#!/bin/sh
set -e
D="$(cd "$(dirname "$0")" && pwd)"
K="${KVANTE:-$D/../kvante}"
"$K" "$D/test_sim.c"
"$K" "$D/test_op.kv"
echo "PASS: all SIMD + opcode silicon tests passed"
