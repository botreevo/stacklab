#!/bin/bash
# Tetrises against time a move at 10,000 pieces: the record network, pruner and rate table, only the search changed. PLAN.md, "One curve of Tetrises against time at 10,000 pieces". Run from training/.
# usage: tools/deepcurve.sh OUTDIR STEP     (4 cores with AVX-512; finished parts are kept, so run it again to go on)
#   build   programs (needs tools/deeprace.sh OUTDIR build first, for the luck), and checks: stored races repeat, and MEMO changes no move
#   pick    the candidates near 0.1, 0.2 and 0.4 ms on block 24, 256 races each
#   races   the settings named in PLAY on blocks 600 and 601, 512 races each
#   time    all of the settings in PLAY in turns on block 60, one job at a time: name, race, ms a move (ROUNDS, 6)
set -e; mkdir -p "$1"; O=$(realpath "$1"); export O PRUNER_NET=models/pruner/larger-high-dial-3.net RATES=results/grown-dial/rate-table-leg-2.csv WITHIN=1e9 N=models/tetris-s24-36-24-96-high-dial-3.bin J=models/tetris-rc-high-dial-1.bin
# name, program, share kept, margin (-: ordinary search), first, top, share kept at close calls. s31: best 3, two ahead with 1 reply; s30: one ahead. near0: one piece ahead, two at close calls
export SETTINGS="greedy greedy .97 -
one2 s20 .97 -
one3 s30 .97 -
one3less s30 .8 -
near100 near0 .97 -1 100 3 .9
near100c13 near0 .97 13 100 3 .9
near250c13 near0 .97 13 250 3 .9
near250c40 near0 .97 40 250 3 .97
near250c80 near0 .97 80 250 3 .97
two50 lookrace .8 -1 50 3 .8
two100less lookrace .9 -1 100 3 .9
two100 lookrace .97 -1 100 3 .97
ordinary s31 .97 -
record lookrace .97 13 250 3 .97
ordinary4 s42 .97 -
close40 lookrace .97 40 0 3 .97
ordinary6 s63 .97 -
close160 lookrace .97 160 0 3 .97"
use(){ read _ p k m f t d < <(grep "^$1 " <<<"$SETTINGS"); export PRUNE=99,$k; unset LOOK MARGIN FIRST TOP DEEP; [ "$m" = - ] || export LOOK=0,1,0,0 MARGIN=$m FIRST=$f TOP=$t DEEP=$d; }
one(){ use $1; f=$O/races/$1-$2-$3; [ -s $f.luck ] && return
 RACES=$3-$(($3+7)) TIMES=$f.moves timeout 1500 $O/$p $2 $2 $N > $f.tmp 2> $f.err && mv $f.tmp $f.csv && timeout 600 $O/dialluck $f.moves $J results/dial/rate-table-high-1.csv > $f.ltmp 2>> $f.err && mv $f.ltmp $f.luck && rm $f.moves || { echo "FAILED $1 $2 $3" >&2; exit 255; }; }
play(){ mkdir -p $O/races; for n in $1; do for b in $2; do for r in $(seq 0 8 248); do echo $n $b $r; done; done; done | xargs -P ${WORKERS:-4} -L 1 bash -c 'one $0 $1 $2'; }
export -f use one
cc="gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DCAP=1 -DSPATIAL=1 -DDELTA=2 -DSTART=-10 -DLONG_CYCLE=1 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DWIDTH=24 -DROWF=36 -DCOLF=24 -DHID=96 -DREBORN=1 -DDISCOUNT=.997 -DDIAL=64 -DDIAL_LOW=3600. -DDIAL_HIGH=72000000. -DDIALRACE=1 -DPRUNER=1 -DRACE_H=10000 -DPLAY_H=10000"
case $2 in
build) make(){ $cc -DSEARCH=$2 -DREPLIES=$3 -DMEMO=$4 -DNEAR=$5 src/lookrace.c -o $O/$1 -lm -ldl; }
 make greedy 0 0 18 1; for x in 20 30 31 42 63; do make s$x ${x:0:1} ${x:1:1} 18 1; done; make near0 3 1 18 0; make near0plain 3 1 0 0; make s42plain 4 2 0 1; make s30plain 3 0 0 1
 # stored races: name, stored file, its name for the player. 602/118 and 603/186 die under the ordinary player
 stored(){ use $1; RACES=$5-$5 $O/$p $4 $4 $N 2>/dev/null | python3 -c "
import csv,sys;a=[r for r in csv.DictReader(sys.stdin)][0];b=[r for r in csv.DictReader(open('results/grown-dial/$2.csv')) if (r['player'],r['block'],r['race'])==('$3','$4','$5')][0]
ok=all(a[c]==b[c] for c in ('points','tetrises','nes','pieces'));print('$1 $4/$5 stored race','repeats' if ok else 'DOES NOT REPEAT',b['tetrises'],b['pieces']);sys.exit(not ok)"; }
 for x in "600 0" "602 118" "603 186"; do stored ordinary new-pruner-97 grown97 $x; done
 died(){ python3 -c "
import csv;print(*[r['block']+' '+r['race'] for r in csv.DictReader(open('results/grown-dial/$1.csv')) if r['player']=='$2' and r['block'] in('600','601') and int(r['pieces'])<10000][:2],sep='\n')"; }
 while read b r; do stored close40 deeper-40 deeper40 $b $r; done <<<"$(died deeper-40 deeper40)
600 0"
 while read b r; do stored ordinary6 more-time more-time $b $r; done <<<"$(died more-time more-time)
600 0"
 for x in "near250c13 near0" "ordinary4 s42" "one3 s30"; do set -- "$O" build $x; use $3; for q in $4 $4plain; do RACES=0-3 $O/$q 60 60 $N 2>/dev/null | cut -d, -f1-8 > $O/memo.$q; done; cmp $O/memo.$4 $O/memo.$4plain && echo "$3: the same with MEMO and without, $(awk -F, 'NR>1&&$4==1' $O/memo.$4 | wc -l) of 4 races end early"; done;;
pick) play "near100 one3less one2 one3 near100c13 near250c13 two50 near250c40 near250c80 two100less two100" 24;;
races) play "$PLAY" "600 601";;
time) for i in $(seq 0 $((${ROUNDS:-6}-1))); do for n in $PLAY; do use $n; RACES=$i-$i $O/$p 60 60 $N 2>/dev/null | awk -F, -v n=$n -v i=$i 'NR>1{printf "%s,%d,%.4f\n",n,i,1000*$12/$7}'; done; done;;
*) sed -n 2,8p "$0"; exit 2;;
esac
