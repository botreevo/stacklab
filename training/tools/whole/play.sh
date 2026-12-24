#!/bin/bash
# play.sh NAME PROGRAM NETWORK PRUNER TABLE PRICE BLOCK : a block and its luck. Skips what is done.
cd "$(dirname "$0")"; export PRUNE=99,.8 PRUNER_NET=$4 ADAPT=$5
mkdir -p out; o=out/$1-$7; [ -f $o-luck.csv ] && exit 0
TIMES=$o.times PRICE=$6 ./$2 $7 $7 $3 > $o.tmp 2> $o.err && ./luck $o.times ../../models/taught/five-pair-1-24000-avg3000.bin > $o-luck.tmp 2>> $o.err && [ $(wc -l < $o-luck.tmp) = 257 ] && gzip -f $o.times && mv $o.tmp $o.csv && mv $o-luck.tmp $o-luck.csv
