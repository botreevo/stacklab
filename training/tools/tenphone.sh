#!/bin/bash
# Build src/tenphone.c, the search for perfect tens as a library: tools/tenphone.sh OUT makes OUT/native (its test program), and with ZIG="path/to/zig cc"
# OUT/simd.wasm and OUT/plain.wasm (without SIMD). Run from training/.
set -e; O=$1; mkdir -p $O; D="-std=gnu11 -O3 -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DEXPECT=1 -DSURVIVAL=0 -DCACHES=3 -DTEN=1 -DPRUNER=1"
gcc $D -march=native -DPHONE_MAIN src/tenphone.c -lm -o $O/native
[ -z "$ZIG" ] || for v in simd:-msimd128 plain:; do $ZIG $D -target wasm32-wasi -mexec-model=reactor -s ${v#*:} src/tenphone.c -lm -o $O/${v%%:*}.wasm; done
