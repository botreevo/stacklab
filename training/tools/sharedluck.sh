#!/bin/bash
# Built by tools/pieceluckbuild.sh into $F, which also gets the races.
# share NAME PLAYER LAPSE SLIPS DEAL LENGTH FIRST LAST ; DEAL is same, own (ranked by the player's own value) or weak (by the 1,003-weight network)
F=$(realpath $F); cd "$(dirname "$0")/.."; O=${OUT:-$F/share}; mkdir -p $O; T=models/taught/five-pair-1-24000-avg3000.bin; S=models/small/totals-1003-642556484-10000.bin
case $2 in taught) B=r-rc M=$T K=taught;; taught2) B=r-rc M=models/taught/five-pair-2-24000-avg3000.bin K=taught;; 13342) B=r-s8 M=results/size/xs-1103189712-16000.bin K=13342;; 1003) B=r-c59 M=$S K=1003;; esac
o=$O/$1-$7; [ -s $o.csv ] && exit
[ $3 != 0 ] && export LAPSE=$3 MISTAKE=near; [ $4 != 0 ] && export SLIPS=$4
case $5 in own) export DEALING=place RANK=$F/k-$K.so RANK_MODEL=$M;; weak) export DEALING=place RANK=$F/k-1003.so RANK_MODEL=$S;; esac
LUCK=1 TRACE=$o.trace $F/$B $F/k-taught.so $T $M 0 $7 $8 $6 > $o.tmp && cut -d, -f1-3 $o.trace | gzip -1 > $o.gz && rm $o.trace && mv $o.tmp $o.csv
