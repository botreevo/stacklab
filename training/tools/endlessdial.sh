#!/bin/bash
# An endless Tetris-only player with a Tetris-rate dial, from random weights: the chain behind models/tetris-s24-36-24-96-dial-*.bin.
# usage: endlessdial.sh SEED OUT        One thread, or THREADS=4. Resumable: the same command carries on.
#   0 survivor, risk only   1 a life worth 50,000 Tetrises, log loss, no bank   2 worth 500,000, mean loss and bank
#   3 the dial, 40,000 to 40M, from 2 and with its bank
# Stages 0-2 are 3,900 updates, the rate falling over the last 975. The dial is 7,800, falling over 1,950.
# The shape is H/R/C/D (24/36/24/96, 115,670 weights). SHRINK=100 divides every length, to try the chain.
# Stage 2's bank begins with near-death boards from smaller survivors, models/bank-own-{1,2}.txt; BANK2 is another file. FROM1=MODEL skips to stage 2 from a stage 1 network: one of my
# two seeds never found Tetrises in stage 1 and went on from the other's.
set -e
cd "$(dirname "$0")/.."; T=$PWD; s=$1; mkdir -p "$2"; O=$(cd "$2" && pwd); k=${SHRINK:-1}; H=${H:-24}; R=${R:-36}; C=${C:-24}; D=${D:-96}
u=$((3900/k)); f=$((975/k)); keep=$((1000/k)); B=$O/build-$H-$R-$C-$D${THREADS:+-t$THREADS}
exec 8>"$O/build.lock"; flock 8
if [ ! -e "$B/ok" ]; then
 shape="-DROWF=$R -DCOLF=$C -DHID=$D -DSTART=-10 -DFAST=1 -DSWIFT=${SWIFT:-0} -mprefer-vector-width=512${THREADS:+ -DTHREADS=$THREADS -DEXPECT=1 -fopenmp}"; tet="-DTETRIS_ONLY=1 -DLONG_CYCLE=1"; mk="make -s ARCH=native CAP=1 WIDTH=$H SPATIAL=1 DELTA=2"
 $mk CFLAGS="$shape" BUILD="$B/risk" "$B/risk/live"; $mk CFLAGS="$shape $tet" BUILD="$B/one" "$B/one/both" "$B/one/selfprice"
 $mk CFLAGS="$shape $tet -DDIAL=64 -DDIAL_HIGH=1200*4e7" BUILD="$B/dial" "$B/dial/both" "$B/dial/selfprice"; touch "$B/ok"
fi
flock -u 8; exec 8>&-
go(){ mkdir -p "$O/$1-s$s"; cd "$O/$1-s$s"; exec 9>lock; flock -n 9 || { echo "$1-s$s already running"; exit 1; }; }
banked(){ export LOSS=mean ADAPT=0 BANK=16 BANK_FROM=own BANK_SAFE=-9 BANK_BOARDS=$1; }
one=${FROM1:-$O/1-50k-s$s/model-$s.bin}
if [ ! "$FROM1" ]; then
 go 0-survivor; [ -e model-$s.bin ] || "$B/risk/live" run $s $u $f $keep >> out 2>&1
 go 1-50k; [ -e model-$s.bin ] || "$B/one/both" run $s $u $f $keep 60000000 "$O/0-survivor-s$s/model-$s.bin" >> out 2>&1
 [ $k -gt 1 ] || tail -n1 log-$s.csv | awk -F, '{exit !($5>=20)}' || { echo "stage 1 found no Tetrises: rerun with FROM1=another seed's model"; exit 1; }
fi
go 2-500k; ls final-* > /dev/null 2>&1 || ( banked "${BANK2:-$T/models/bank-own-$((2-s%2)).txt}"; "$B/one/selfprice" run $s $u $f $keep 600000000 both:"$one" >> out 2>&1 )
[ -e bank.txt ] || [ $k = 1 ] || cp "${BANK2:-$T/models/bank-own-1.txt}" bank.txt # too short a run to leave a resume file
[ -e bank.txt ] || python3 "$T/tools/bank.py" resume-$s.bin bank.txt
two=$(ls "$PWD"/final-*.bin); bank=$PWD/bank.txt
go 3-dial; ls final-* > /dev/null 2>&1 || ( banked "$bank"; "$B/dial/selfprice" run $s $((u*2)) $((f*2)) $keep 1800000000 dial:"$two" >> out 2>&1 )
echo "seed $s ended: $(ls "$PWD"/final-*.bin)"
