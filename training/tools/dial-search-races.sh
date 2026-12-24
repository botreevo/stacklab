#!/bin/bash
# A finished 10,000-piece dial (24-36-24-96) against the record player, with search at the record's setting: its rate table, its pruner, a fair time, then races. Run from training/.
# Steps carry on where they stopped. Commands as for results/grown-dial/race-draw-97.csv.
# usage: PYTHON=python-with-torch tools/dial-search-races.sh NETWORK OUTDIR STEP      (4 cores with AVX-512)
#   build    programs, then a check: the record player has to repeat a stored race (a minute)
#   table    Tetris rate at each price of a life (3 minutes)
#   pruner   labels 15 minutes on 2 cores, then the record pruner's 37,376 steps on 4 (about 35 minutes in all)
#   time     ms a move beside the record player, taking turns, nothing else running (2 minutes). More than 3% apart: change KEEP, the share of replies kept (.97), by time alone
#   races    1,024 races of 10,000 pieces, blocks 600-603, with KEEP, and their luck (an hour)
#   join     all of them in OUTDIR/races.csv, named PLAYER (new). Prints no result
set -e
net=$(realpath "$1"); mkdir -p "$2"; out=$(realpath "$2"); KEEP=${KEEP:-.97}; judge=models/tetris-rc-high-dial-1.bin
dial="-DREBORN=1 -DDISCOUNT=.997 -DDIAL=64 -DDIAL_LOW=3600. -DDIAL_HIGH=72000000."; shape="-DWIDTH=24 -DROWF=36 -DCOLF=24 -DHID=96"
cc="gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DCAP=1 -DSPATIAL=1 -DDELTA=2 -DSTART=-10 -DLONG_CYCLE=1 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1"
record(){ PRUNE=99,.97 PRUNER_NET=models/pruner/larger-high-dial-3.net RATES=results/grown-dial/rate-table-leg-2.csv "$out/race" $1 $1 models/tetris-s24-36-24-96-high-dial-3.bin; }
new(){ PRUNE=99,$KEEP PRUNER_NET=$out/fit/pruner.net RATES=$out/rates.csv "$out/race" $1 $1 "$net"; }
luck(){ "$out/dialluck" $1 $judge results/dial/rate-table-high-1.csv; }
export -f new luck; export net out KEEP judge
case $3 in
build) $cc $shape $dial src/both.c -o "$out/both" -lm -ldl; $cc -DWIDTH=16 $dial src/dialluck.c -o "$out/dialluck" -lm -ldl
 $cc $shape $dial -DDIALRACE=1 -DPRUNER=1 -DRACE_H=10000 -DPLAY_H=10000 -DSEARCH=3 -DREPLIES=1 src/race.c -o "$out/race" -lm -ldl
 RACES=0-0 TIMES=$out/check.moves record 600 > "$out/check.csv" 2> /dev/null; luck "$out/check.moves" > "$out/check.luck"; rm "$out/check.moves"
 grep -q "^600,0,835200,696,0,7.2678,5.0119,2.2558$" "$out/check.luck" && echo "the stored race repeats exactly" || { echo "NOT the stored race:"; cat "$out/check.luck"; exit 1; };;
table) [ -f "$out/rates.done" ] || { LOW=3 HIGH=60000 STEP=2 WORKERS=4 PIECES=500000 SEED=71 python3 tools/dialrates.py table "$out/both" "$net" "$out/rates.csv" > "$out/rates.out"; touch "$out/rates.done"; };;
pruner) [ -s "$out/fit/pruner.net" ] && [ -s "$out/fit/three.txt" ] || RATES=$out/rates.csv PYTHON=${PYTHON:-python3} RECORD=5 PRUNER_STEPS=37376 PRUNER_THREADS=4 FLAGS="-DTETRIS_ONLY=1 -DSTART=-10 -DLONG_CYCLE=1 -mprefer-vector-width=512 $dial -DDIALRACE=1 -DRACE_H=10000 -DPLAY_H=10000 -DROWF=36 -DCOLF=24 -DHID=96" \
  tools/refit.sh "$net" "$out/fit" "ARCH=native SPATIAL=1 WIDTH=24 CAP=1 DELTA=2";;
time) for i in 1 2 3 4 5; do for p in new record; do RACES=0-0 TIMES=$out/time.moves $p 60 2>&1 > /dev/null | sed "s/^/$p /"; done; done | awk '{for(i=2;i<=NF;i++)if($i~/^us.move/)s[$1]+=$(i-1);n[$1]++}END{for(k in s)printf "%s %.1f us a move\n",k,s[k]/n[k]}'; rm -f "$out/time.moves";;
races) mkdir -p "$out/races"
 one(){ f=$out/races/$1-$2; [ -s $f.luck ] && return; RACES=$2-$(($2+7)) TIMES=$f.moves new $1 > $f.tmp 2> $f.err && mv $f.tmp $f.csv && luck $f.moves > $f.ltmp 2>> $f.err && mv $f.ltmp $f.luck && rm $f.moves; }; export -f one
 for r in $(seq 0 8 248); do for b in 600 601 602 603; do echo $b $r; done; done | xargs -P 4 -L 1 bash -c 'one $0 $1'
 [ $(ls "$out"/races/*.luck | wc -l) = 128 ] && touch "$out/races.done";;
join) python3 - "$out" ${PLAYER:-new} <<'P'
import csv,glob,sys
out,player=sys.argv[1:];N={}
for f in glob.glob(out+'/races/*.luck'):
 C={(r['block'],r['race']):r for r in csv.DictReader(open(f[:-5]+'.csv'))}
 for j in csv.DictReader(open(f)):
  c=C[j['block'],j['race']];assert c['tetrises']==j['tetrises']
  N[int(j['block']),int(j['race'])]=[player,j['block'],j['race'],c['points'],c['tetrises'],c['nes'],c['pieces'],int(int(c['pieces'])<10000),j['luck'],j['made'],j['lost'],c['lines']]
assert len(N)==1024,len(N)
w=csv.writer(open(out+'/races.csv','w'),lineterminator='\n');w.writerow('player,block,race,points,tetrises,nes,pieces,topped,luck,made,lost,lines'.split(','));w.writerows(N[k] for k in sorted(N));print('1024 races in',out+'/races.csv')
P
;;
*) sed -n 2,12p "$0"; exit 2;;
esac
