#!/bin/bash
# Tests a seed of the larger high-rate dial as seed 1 was tested (results/dial/larger-high-plan.md). Run from training/. Each step is skipped when its result is there.
# usage: PYTHON=python-with-torch tools/larger-high-test.sh NETWORK SEED OUTDIR build|table|pruner|races|lives60|lives54|compare
#   build    the four programs (seconds)
#   table    Tetris rate at each price of a life, 500,000 pieces each (4 cores, about 10 minutes)
#   pruner   its own pruner (2 cores for 15 minutes, then 1 for 50); needs table
#   races    10,000 pieces, block 1 races 0-159, best 3 two ahead, pruner kept to 80%, and their luck (4 cores, about 10 minutes); needs pruner
#   lives60  20 million pieces at a 60% rate, no search (1 core, about 70 minutes); needs table
#   lives54  lives at 54% by replaying dangerous boards (1 core, about an hour); needs table
#   compare  less high dial 1 with its own pruner (kept to 99%) on the same races, from results/dial/larger-high-10000.csv
set -e
net=$(realpath "$1"); seed=$2; mkdir -p "$3"; out=$(realpath "$3"); judge=models/tetris-rc-high-dial-1.bin; py=${PYTHON:-python3}
dial="-DSTART=-10 -DLONG_CYCLE=1 -DFAST=1 -mprefer-vector-width=512 -DREBORN=1 -DDISCOUNT=.997 -DDIAL=64 -DDIAL_LOW=3600. -DDIAL_HIGH=72000000. -DTETRIS_ONLY=1 -DSWIFT=${SWIFT:-0}"
shape="-DROWF=36 -DCOLF=24 -DHID=96"
cc="gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DCAP=1 -DSPATIAL=1 -DDELTA=2 $dial"
case $4 in
build) $cc -DWIDTH=24 $shape src/both.c -o "$out/both" -lm -ldl
 $cc -DWIDTH=24 $shape -DDIALRACE=1 -DPRUNER=1 -DRACE_H=10000 -DPLAY_H=10000 -DSEARCH=3 -DREPLIES=1 src/race.c -o "$out/race" -lm -ldl
 $cc -DWIDTH=16 src/dialluck.c -o "$out/dialluck" -lm -ldl;;
table) [ -f "$out/rates.done" ] || { LOW=3 HIGH=60000 STEP=2 WORKERS=${WORKERS:-4} PIECES=500000 SEED=7$seed python3 tools/dialrates.py table "$out/both" "$net" "$out/rates.csv" > "$out/rates.out"; touch "$out/rates.done"; };;
pruner) RATES=$out/rates.csv PYTHON=$py RECORD=5 FLAGS="${dial/-DFAST=1 /} -DDIALRACE=1 -DRACE_H=10000 -DPLAY_H=10000 $shape" tools/refit.sh "$net" "$out/fit" "ARCH=native SPATIAL=1 WIDTH=24 CAP=1 DELTA=2";;
races) export RATES=$out/rates.csv PRUNER_NET=$out/fit/pruner.net PRUNE=99,.8 out net judge
 one(){ f=$out/races-$1; [ -s $f.csv ] || { RACES=$1-$(($1+15)) TIMES=$f.moves "$out/race" 1 1 "$net" > $f.tmp 2> $f.err && mv $f.tmp $f.csv; }
  [ -s $f.luck ] || { "$out/dialluck" $f.moves $judge results/dial/rate-table-high-1.csv > $f.ltmp 2>> $f.err && mv $f.ltmp $f.luck; }; }; export -f one
 seq 0 16 144 | xargs -P ${WORKERS:-4} -I{} bash -c 'one {}';;
lives60) [ -s "$out/lives60.csv" ] || WORKERS=1 PIECES=20000000 SEED=9$seed python3 tools/dialrates.py check "$out/both" "$net" "$out/rates.csv" "$out/lives60.csv" 60;;
lives54) [ -s "$out/lives54.csv" ] || WIDTH=24 SPATIAL=1 DELTA=2 WORKERS=1 PIECES=2000000 FLAGS="$shape ${dial/-DLONG_CYCLE=1 /}" python3 tools/raredeaths.py "$out/lives54.csv" larger-$seed-54=both:$net:$(python3 tools/dialrates.py price "$out/rates.csv" 54);;
compare) python3 - "$out" <<'P'
import csv, glob, sys, numpy as np
key = lambda r: (int(r['block']), int(r['race']))
mine = {key(r): r for f in glob.glob(sys.argv[1] + '/races-*.luck') for r in csv.DictReader(open(f))}
race = {key(r): r for f in glob.glob(sys.argv[1] + '/races-*.csv') for r in csv.DictReader(open(f))}
file = list(csv.DictReader(open('results/dial/larger-high-10000.csv')))
def stored(p): return {key(r): r for r in file if r['player'] == p}
assert sorted(mine) == sorted(race) == [(1, i) for i in range(160)], f'{len(mine)} judged, {len(race)} raced, of 160'
def show(name, t, u): print(f'{name:44} Tetrises {t.mean():+7.1f} +/- {t.std(ddof=1)/len(t)**.5:.1f}, less luck {u.mean():+7.1f} +/- {u.std(ddof=1)/len(u)**.5:.1f}')
K = sorted(mine); T = np.array([float(mine[k]['tetrises']) for k in K]); U = T - [float(mine[k]['made']) + float(mine[k]['lost']) for k in K]
show('this seed', T, U); print(f"NES score {np.mean([float(race[k]['nes']) for k in K])/12000:.2f}% of max, topped out {100*np.mean([int(race[k]['topped']) for k in K]):.1f}%")
for p in 'high dial 1, own pruner, best 3 two ahead, kept 99%', 'larger high dial, own pruner, best 3 two ahead, kept 80%':
    s = stored(p); t = np.array([float(s[k]['tetrises']) for k in K]); u = t - [float(s[k]['made_luck']) + float(s[k]['lost_luck']) for k in K]
    show('less ' + p.replace(', best 3 two ahead', ''), T - t, U - u)
P
;;
*) sed -n 2,12p "$0"; exit 2;;
esac
