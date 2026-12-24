#!/bin/bash
# Carry on the stopped training of one network with many strengths (src/strengths.c). run.sh DIR [SECONDS]: DIR keeps the state and the networks.
# Start again with the same line until it says RUN DONE. Saves every 5 minutes. TEN_TABLE must name the table of perfect-ten endings, as for src/goals.c.
here=$(cd "$(dirname "$0")" && pwd); mkdir -p "$1"; d=$(cd "$1" && pwd); cd "$here/../.."; export PEAK=.0001; unset CORRECT OPINION_OFF FULL
# The program as it was when this began: later versions of src/strengths.c can't read the state.
[ -x "$d/strengths" ] || { git show 14cdf7a:./src/strengths.c > "$d/strengths.c" && gcc -std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=100 -DCLOCK=340 -DROLL=0 -DSLIDING=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=1 -DWAYS=1024 -DSPREAD=1 -DTETRIS_ONLY=1 -DKNOWNI=1 -DEVENLY=1 -DCACHES=2 "$d/strengths.c" -lm -o "$d/strengths"; } || exit 1
[ -f "$d/state" ] || cp "$here/state" "$d/state"; mkdir -p "$d/48000"
"$d/strengths" train "$d/state" models/opinions/early90.bin 48000 48000 ${2:-6900} "$d/48000" || exit 1
n=$(tail -1 "$d/48000/log.csv" | cut -d, -f1); [ "$n" = 48000 ] && echo RUN DONE || echo "stopped at $n, start again"
