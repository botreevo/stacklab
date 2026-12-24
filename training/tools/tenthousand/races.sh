#!/bin/bash
# Blocks 24-25, 512 races each: the record player (97% of replies kept) and both seeds, 8 races at a time. Skips what is done. CORES=4
cd "$(dirname "$0")"; [ $(ls price-* | wc -l) = 2 ] || { echo "run prices.sh first"; exit 1; }; mkdir -p out
one(){ M=../../models R=../../results o=out/$1-$2-$3; [ -s $o.luck ] && return; export TIMES=$o.moves RACES=$3-$(($3+7))
 if [ $1 = record ]; then RATES=$R/grown-dial/rate-table-leg-2.csv PRUNE=99,.97 PRUNER_NET=$M/pruner/larger-high-dial-3.net ./drace $2 $2 $M/tetris-s24-36-24-96-high-dial-3.bin > $o.tmp 2> $o.err
 else PRUNE=99,.8 PRUNER_NET=$M/pruner/simple-$1-medium.net ADAPT=$M/adaptive/simple-$1-three-ahead.txt PRICE=$(cat price-$1) ./rrace $2 $2 $M/playouts/simple-$1.bin > $o.tmp 2> $o.err; fi &&
 mv $o.tmp $o.csv && ./dialluck $o.moves $M/tetris-rc-high-dial-1.bin $R/dial/rate-table-high-1.csv > $o.ltmp 2>> $o.err && [ $(wc -l < $o.ltmp) = 9 ] && mv $o.ltmp $o.luck && rm $o.moves; }; export -f one
for r in $(seq 0 8 248); do for b in 24 25; do for s in record 20261224 20261225; do echo $s $b $r; done; done; done | xargs -P${CORES:-4} -L1 bash -c 'one $0 $1 $2'; date -u; echo "$(ls out/*.luck | wc -l) of 192 parts"
