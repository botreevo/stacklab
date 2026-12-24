#!/bin/bash
# Every race, blocks in order so that a stop leaves whole blocks. Skips what is done.
cd "$(dirname "$0")"; M=../../models; TP=$M/pruner/tetris-only-1-24000-avg3000-medium.net TT=$M/adaptive/tetris-only-1-24000-avg3000-three-ahead.txt
[ $(ls price-* | wc -l) = 3 ] || { echo "run prices.sh first"; exit 1; }
for b in {0..31}; do
 echo finished rrace run/network.bin run/pruner.net run/table.txt $(cat price-finished) $b
 echo borrowed rrace run/network.bin $TP $TT $(cat price-borrowed) $b
 echo before rrace run/state/model-105600.bin run/pruner.net run/table.txt $(cat price-before) $b
done | xargs -P${CORES:-4} -L1 ./play.sh; date -u; echo "$(ls out/*-luck.csv | wc -l) of 96 blocks"
