#!/bin/bash
# Builds src/guideask.c for each network of the guide's cohort: guide.sh WORK     and then WORK/ask-NAME ..., with WORK/nets.csv giving each one's model and price
# Six networks from separate random weights, each trained on its own games alone to a 40% Tetris rate by tools/endless40.sh.
set -e; mkdir -p "$1"; W=$(cd "$1" && pwd); cd "$(dirname "$0")/.."; : > $W/nets.csv
while read -r n h r c d price m; do
 gcc -std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -w -Isrc -DCAP=1 -DSPATIAL=1 -DDELTA=2 -DWIDTH=$h -DROWF=$r -DCOLF=$c -DHID=$d -DSTART=-10 -DFAST=1 -DSWIFT=$([ $c = 0 ] && echo 1 || echo 2) -DTETRIS_ONLY=1 -DLONG_CYCLE=1 -DROLL=0 -DSLIDING=0 src/guideask.c -lm -ldl -o $W/ask-$n
 echo "$n,$PWD/models/$m,$price" >> $W/nets.csv
done <<N
A 24 36 24 96 3664817195 tetris-s24-36-24-96-steady40-54-long.bin
B 24 36 24 96 3869700486 tetris-s24-36-24-96-steady40-61-long.bin
C 40 60 40 160 4195917086 tetris-s40-60-40-160-steady40-103-short.bin
D 14 22 16 64 152788520 tetris-s14-22-16-48-steady40-92-short-padded-64.bin
E 16 24 0 64 92785131 tetris-s16-24-0-64-steady40-87-short.bin
F 8 12 8 32 178181015 tetris-s8-12-8-32-steady40-111-short.bin
N
