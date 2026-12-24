#!/bin/bash
# Blocks 8-23 for both seeds, blocks in order. Skips what is done. CORES=4
cd "$(dirname "$0")"; [ $(ls price-* | wc -l) = 2 ] || { echo "run prices.sh first"; exit 1; }
one(){ M=../../models o=out/$1-$2; [ -f $o-luck.csv ] && return; export PRUNE=99,.8 PRUNER_NET=$M/pruner/simple-$1-medium.net ADAPT=$M/adaptive/simple-$1-three-ahead.txt PRICE=$(cat price-$1)
 TIMES=$o.times ./rrace $2 $2 $M/playouts/simple-$1.bin > $o.tmp 2> $o.err && ./luck $o.times $M/taught/five-pair-1-24000-avg3000.bin > $o-luck.tmp 2>> $o.err && [ $(wc -l < $o-luck.tmp) = 257 ] && rm $o.times && mv $o.tmp $o.csv && mv $o-luck.tmp $o-luck.csv; }; export -f one
mkdir -p out; for b in {8..23}; do for s in 20261224 20261225; do echo $s $b; done; done | xargs -P${CORES:-4} -L1 bash -c 'one $0 $1'; date -u; echo "$(ls out/*-luck.csv | wc -l) of 32 blocks"
