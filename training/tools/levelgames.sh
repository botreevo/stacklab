#!/bin/bash
# one NAME NET SLIP KEEP SEED GAMES [random]
F=$(realpath $F); cd "$(dirname "$0")/.."; L=$F; mkdir -p $L/g; o=$L/g/$1-$5; [ -s $o.csv ] && exit
case $2 in taught) M=models/taught/five-pair-1-24000-avg3000.bin;; 13342) M=results/size/xs-1103189712-16000.bin;; 4178) M=results/size4000/rc15-100000005-steered-40000.bin;; *) M=models/small/totals-$2-642556484-10000.bin;; esac
[ -n "$7" ] && export MISTAKE=$7
SLIP=$3 KEEP=$4 $L/l-$2 games $M $5 $6 $o.bin > $o.tmp && mv $o.tmp $o.csv
