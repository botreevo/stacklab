#!/bin/bash
# Built by tools/pieceluckbuild.sh into $F, which also gets the races.
# piece NAME PLAYER LAPSE REFERENCE Z LENGTH FIRST LAST : even odds (Z 0) or luck dealt by REFERENCE's forecast, with the luck of the pieces
F=$(realpath $F); cd "$(dirname "$0")/.."; O=$F/piece; mkdir -p $O; name=$1; T=models/taught/five-pair-1-24000-avg3000.bin
case $2 in taught) B=r-rc M=$T;; 13342) B=r-s8 M=results/size/xs-1103189712-16000.bin;; 4178) B=r-s4 M=results/size4000/rc15-100000005-steered-40000.bin;; 1003) B=r-c59 M=models/small/totals-1003-642556484-10000.bin;; 238) B=r-c14 M=models/small/totals-238-642556484-10000.bin;; esac
case $4 in clean) N=five-pair-1-24000-forecast; Q=taught; JL=;; own) J=$F/j-$2.so; W=$M; case $2$3 in taught0) N=five-pair-1-24000-forecast Q=taught;; taught.1) N=five-pair-1-24000-slips-10-forecast Q=slips JL=.1;; taught.05) JL=.05 N=five-pair-1-24000-slips-05-forecast Q=five-pair-1-24000-slips-05;; taught.2) JL=.2 N=five-pair-1-24000-slips-20-forecast Q=five-pair-1-24000-slips-20;; *) N=weights-$2-forecast Q=weights-$2;; esac;; slips) N=five-pair-1-24000-slips-10-forecast; Q=slips; JL=.1;; esac
export FEATURES=$F/features.so FEATURES_MODEL=$T
o=$O/$name-$7.csv; [ -s $o ] && exit
[ "$5" != 0 ] && export BUDGET=$5 BUDGET_RULE=share
[ "$3" != 0 ] && export LAPSE=$3 MISTAKE=near
# the judge's own slips are its LAPSE: JUDGE_LAPSE overrides it
export JUDGE_LAPSE=${JL:-0} LUCK=1 LENGTH=$6 FORECAST=models/luck/$N.net LUCK_TABLE=results/luck/$Q-table.csv
$F/$B ${J:-$F/j-taught.so} ${W:-$T} $M 0 $7 $8 $6 > $o.tmp && mv $o.tmp $o
