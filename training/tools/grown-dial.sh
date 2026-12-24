#!/bin/bash
# Grows a high-rate dial from a finished one-price network of the larger shape, as results/grown-dial was (PLAN.md, "The high dial grown again from a better parent"). Run from training/. Steps with a result are skipped, and training carries on from its last 1,000 updates.
# usage: tools/grown-dial.sh PARENT SEED OUTDIR STEP      (4 cores with AVX-512)
#   build    programs (seconds)
#   check    the parent plays the same with a dial that does nothing yet (seconds; prints pairs of equal lines)
#   leg1     11,700 updates, the rate falling over the last 2,925 (4 threads, 34 minutes)
#   table    Tetris rate at each price of a life, 500,000 pieces each (4 cores, 3 minutes)
#   gate     10,000 pieces without search, blocks 20-23, 1,024 races, and their luck (4 cores, about 10 minutes)
#   compare  less the larger dial after its own first 11,700 updates, on the same races, from results/grown-dial/gate.csv
#   leg2     11,700 more updates the same way
#            RAMP=200 lets the learning rate rise over the first 200. Without it the restart can wreck the network (results/grown-dial/restart-jolt.csv)
#            LEG2=n makes it n updates. snap, running beside it, keeps its state from just before update 8,775, and short finishes that at 11,700
#   more     MORE=46800 updates more from PARENT, a finished dial, in one leg. Set RAMP=200: a start from a finished network can break without it
#   table2   its rate table after leg 2
#   pruner   its own pruner (2 cores for 15 minutes, then 1 for 50; steps are timed, so leave those cores free)
#   races    10,000 pieces with search, best 3 two ahead, 1 reply, kept to 80%, blocks 24-25, 512 races, and their luck (4 cores, about 20 minutes)
#   lives    with search: 4 million pieces and replays at 60% (best 3 when the risk is above e^-7) and 64% (above e^-6), and 40 million pieces of direct play at 64% (4 cores, or WORKERS)
set -e
parent=$(realpath "$1"); seed=$2; mkdir -p "$3"; out=$(realpath "$3"); T=$PWD; judge=$T/models/tetris-rc-high-dial-1.bin
cc="gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DCAP=1 -DSPATIAL=1 -DDELTA=2 -DSTART=-10 -DLONG_CYCLE=1 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1"
dial="-DREBORN=1 -DDISCOUNT=.997 -DDIAL=64 -DDIAL_LOW=3600. -DDIAL_HIGH=72000000."; shape="-DWIDTH=24 -DROWF=36 -DCOLF=24 -DHID=96"
export LOSS=mean ADAPT=0 OMP_NUM_THREADS=4 OMP_WAIT_POLICY=passive
leg(){ mkdir -p "$out/$1"; cd "$out/$1"; ls final-* > /dev/null 2>&1 || "$out/trainer" run $seed ${3:-11700} 2925 900 240000 "$2"; cd "$T"; }
case $4 in
build) $cc $shape src/both.c -o "$out/plain" -lm -ldl; $cc $shape $dial src/both.c -o "$out/both" -lm -ldl; $cc $shape $dial src/selfprice.c -o "$out/one" -lm -ldl
 $cc $shape $dial -DTHREADS=4 -DEXPECT=1 -fopenmp src/selfprice.c -o "$out/trainer" -lm -ldl; $cc -DWIDTH=16 $dial src/dialluck.c -o "$out/dialluck" -lm -ldl;;
check) mkdir -p "$out/check"; cd "$out/check"; "$out/one" run 1 0 0 0 240000 dial:$parent
 for p in ${PRICE:-2855364594} 360000; do "$out/plain" play $parent $p 5 100000 99999 | cut -d, -f3-10; "$out/both" play final-1-240000.bin $p 5 100000 99999 | cut -d, -f3-10; done;;
leg1) WAS=.99 leg leg1 dial:$parent;; # WAS: the parent looked ahead with a discount of .99
leg2) leg leg2 both:$(ls "$out"/leg1/final-*) ${LEG2:-11700};;
more) leg more both:$parent ${MORE:-46800};; # PARENT is itself a finished dial
snap) while sleep 20; do f=$out/leg2; n=$(tail -n 1 $f/log-$seed.csv 2>/dev/null | cut -d, -f1); [ "${n:-0}" -ge 0 ] 2>/dev/null || continue; [ ${n:-0} -gt 8700 ] && break; mkdir -p "$out/leg2-short/next"; cp $f/resume-$seed.bin $f/log-$seed.csv "$out/leg2-short/next/" 2>/dev/null && mv "$out/leg2-short/next/"* "$out/leg2-short/"; done;;
short) cd "$out/leg2-short"; ls final-* > /dev/null 2>&1 || "$out/trainer" run $seed 11700 2925 0 240000 both:$(ls "$out"/leg1/final-*);;
table) [ -f "$out/rates.done" ] || { LOW=3 HIGH=60000 STEP=2 WORKERS=4 PIECES=500000 SEED=71 python3 tools/dialrates.py table "$out/both" "$(ls "$out"/leg1/final-*)" "$out/rates.csv" > "$out/rates.out"; touch "$out/rates.done"; };;
gate) mkdir -p "$out/gate"; m=$(ls "$out"/leg1/final-*); export out m judge
 one(){ f=$out/gate/$1-$2; [ -s $f.csv ] || { RATES=$out/rates.csv MOVE=1 TIMES=$f.moves RACES=$2-$(($2+63)) "$out/both" race $1 $1 "$m" 1200000 10000 > $f.tmp 2> $f.err && mv $f.tmp $f.csv; }
  [ -s $f.luck ] || { "$out/dialluck" $f.moves "$judge" results/dial/rate-table-high-1.csv > $f.ltmp 2>> $f.err && mv $f.ltmp $f.luck && rm $f.moves; }; }; export -f one
 for b in 20 21 22 23; do for r in 0 64 128 192; do echo $b $r; done; done | xargs -P 4 -L 1 bash -c 'one $0 $1';;
compare) python3 - "$out" <<'P'
import csv,glob,sys,numpy as np
v=lambda r:(float(r['tetrises']),float(r['tetrises'])-float(r['made'])-float(r['lost']),float(r['topped']))
a={(r['block'],r['race']):v(r) for f in glob.glob(sys.argv[1]+'/gate/*.luck') for r in csv.DictReader(open(f))}
S={p:{(r['block'],r['race']):v(r) for r in csv.DictReader(open('results/grown-dial/gate.csv')) if r['player']==p} for p in ('larger','grown')}
K=sorted(a);assert len(K)==1024 and K==sorted(S['larger'])==sorted(S['grown']),len(K)
A=np.array([a[k] for k in K]);se=lambda x:x.std(ddof=1)/len(x)**.5
def show(n,X):print(f'{n:44} Tetrises {X[:,0].mean():+.1f} +/- {se(X[:,0]):.1f}, less luck {X[:,1].mean():+.1f} +/- {se(X[:,1]):.1f}, topped out {X[:,2].sum():+.0f}')
show('this one',A)
for p in S:show('less '+p,A-np.array([S[p][k] for k in K]))
P
;;
table2) [ -f "$out/rates2.done" ] || { LOW=3 HIGH=60000 STEP=2 WORKERS=4 PIECES=500000 SEED=71 python3 tools/dialrates.py table "$out/both" "$(ls "$out"/leg2/final-*)" "$out/rates2.csv" > "$out/rates2.out"; touch "$out/rates2.done"; };;
pruner) [ -s "$out/fit/pruner.net" ] || RATES=$out/rates2.csv PYTHON=${PYTHON:-python3} RECORD=5 FLAGS="-DTETRIS_ONLY=1 -DSTART=-10 -DLONG_CYCLE=1 -mprefer-vector-width=512 $dial -DDIALRACE=1 -DRACE_H=10000 -DPLAY_H=10000 -DROWF=36 -DCOLF=24 -DHID=96" \
  tools/refit.sh "$(ls "$out"/leg2/final-*)" "$out/fit" "ARCH=native SPATIAL=1 WIDTH=24 CAP=1 DELTA=2";;
races) [ -f "$out/race" ] || $cc $shape $dial -DDIALRACE=1 -DPRUNER=1 -DRACE_H=10000 -DPLAY_H=10000 -DSEARCH=3 -DREPLIES=1 src/race.c -o "$out/race" -lm -ldl
 mkdir -p "$out/races"; m=$(ls "$out"/leg2/final-*); export out m judge PRUNE=99,.8 PRUNER_NET=$out/fit/pruner.net RATES=$out/rates2.csv
 one(){ f=$out/races/$1-$2; [ -s $f.csv ] || { TIMES=$f.moves RACES=$2-$(($2+7)) "$out/race" $1 $1 "$m" > $f.tmp 2> $f.err && mv $f.tmp $f.csv; }
  [ -s $f.luck ] || { "$out/dialluck" $f.moves "$judge" results/dial/rate-table-high-1.csv > $f.ltmp 2>> $f.err && mv $f.ltmp $f.luck && rm $f.moves; }; }; export -f one
 for r in $(seq 0 8 248); do for b in 24 25; do echo $b $r; done; done | xargs -P 4 -L 1 bash -c 'one $0 $1';;
lives) mkdir -p "$out/lives"; export out m=$(ls "$out"/leg2/final-*) WIDTH=24 SPATIAL=1 DELTA=2 BUILD=$out/build-lives FLAGS="-DSWIFT=1 -DROWF=36 -DCOLF=24 -DHID=96 -DSTART=-10 -DTETRIS_ONLY=1 -DFAST=1 -mprefer-vector-width=512 $dial"
 make -s ARCH=native CAP=1 WIDTH=24 SPATIAL=1 DELTA=2 BUILD="$BUILD" "CFLAGS=$FLAGS -DLONG_CYCLE=1" "$BUILD/doomboth"
 life(){ p=$(python3 tools/dialrates.py price "$out/rates2.csv" $2); if [ $1 = est ]; then f=$out/lives/est-$2; [ -s $f.csv ] || SEED=47 PIECES=4000000 SEARCH=3 SEARCH_ABOVE=$3 python3 tools/searchedlives.py $f.tmp life-$2=$m:$p > $f.out 2>&1 && mv $f.tmp $f.csv
  else f=$out/lives/direct-$2-$4; [ -s $f.csv ] || { SEARCH=3 SEARCH_ABOVE=$3 "$out/both" play $m $p $4 5000000 999999 > $f.tmp 2>/dev/null && mv $f.tmp $f.csv; }; fi; }; export -f life
 { echo est 60 -7; echo est 64 -6; for s in 1 2 3 4 5 6 7 8; do echo direct 64 -6 90$s; done; } | xargs -P ${WORKERS:-4} -L 1 bash -c 'life $0 $1 $2 $3';;
*) sed -n 2,17p "$0"; exit 2;;
esac
