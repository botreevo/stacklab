#!/bin/bash
# From a network that plays for Tetrises to one that plays to win, against itself, at 130 lines. Every step resumes: run it again and it makes what's missing.
#   NET=weights.bin PRUNER=p.net TABLE=t.txt PRICE=.0002 tools/play_to_win.sh OUT all
# Steps, on four cores: games (10 min), train (90 min), starts (10 min), time (10 min), match (15 min for 2,000 starts). PRICE is the player's own at 340 pieces.
# SEED names the starts' games and the draw. A fresh test needs one of its own, never used before.
set -e; cd "$(dirname "$0")/.."; R=$PWD; mkdir -p $1; export O=$(cd $1 && pwd) NET=$(realpath $NET) PRUNER_NET=$(realpath $PRUNER) ADAPT=$(realpath $TABLE) PRICE=${PRICE:-.0002} PRUNE=99,.8
export FORECAST=$(realpath ${FORECAST:-models/win/forecast-130-tetris-record}.bin) SEED=${SEED:-3997000000} GAMES=${GAMES:-10000} UPDATES=${UPDATES:-9000} STARTS=${STARTS:-2000} BATCH=${BATCH:-100}
[ -x $O/goal ] || { make -s BUILD=$O ARCH=native CFLAGS="-DFAST=1 -DRATE=.0005f" goal; make -s BUILD=$O ARCH=native CFLAGS=-DFAST=1 $O/total-search; }
want(){ case " $STEPS " in *" all "*|*" $1 "*) echo "== $1 $(date -u +%H:%M)";; *) return 1;; esac; }; STEPS="${*:2}"
# where its own games go without search: how far its forecasts miss, and where training begins
if want games; then seq 0 3 | xargs -P4 -I{} bash -c 'f=$O/own{}; [ -s $f ] || { PRICE=1e9 $O/total-search $((3998000000+{}*GAMES/4)) $((GAMES/4)) 12 .5 $NET > $f.tmp && mv $f.tmp $f; }'; cat $O/own? > $O/own.bin; fi
# the correction: it learns the chance of making at least so many more Tetrises, and never sees a rival
if want train; then [ -s $O/win.bin ] || (cd $O; ./goal train $NET own.bin 65 $UPDATES; cp goal-65.bin win.bin); fi
# uneven starts from the searching player's games
if want starts; then
 seq 0 3 | xargs -P4 -I{} bash -c 'f=$O/games-$SEED-{}; [ -s $f ] || { $O/total-search $((SEED+{}*(STARTS/10))) $((STARTS/10)) 12 .5 $NET > $f.tmp && mv $f.tmp $f; }'
 [ -s $O/$SEED.starts ] || THREADS=1 python3 -B win/total.py starts ${FORECAST%.bin}.pt $O/$SEED.starts $STARTS 31 $O/games-$SEED-?
fi
play(){ # NAME RULE PRICE FIRST N DIR STARTS
 export SEARCH_RIVAL=$NET SEARCH_MINE=adaptive LUCK=1 NAME=$1 RULE=$2 MINE=$3 D=$6 S=$7; mkdir -p $D
 seq $4 $BATCH $(($4+$5-1)) | xargs -P4 -I{} bash -c 'f=$D/$NAME.{}; [ -s $f.csv ] || { MINE_PRICE=$MINE $O/goal match $NET $O/own.bin $RULE $FORECAST $S {} $BATCH > $f.tmp 2> $f.err && mv $f.tmp $f.csv; }'; }
# the price at which aiming to win takes as long as its rival, on these starts. Only times are read
if want time; then
 for b in 0 $((STARTS/2)); do for x in 5 9 15; do play x$x $O/win.bin $(python3 -c "print($PRICE*$x)") $b $((2*BATCH)) $O/time-$SEED $O/$SEED.starts; done; done
 python3 - $O/time-$SEED $PRICE > $O/price-$SEED <<'P'
import glob,math,re,sys
v=[]
for x in (5,9,15):
    t=[re.search(r'move ([\d.]+), rival ([\d.]+)',open(f).read()).groups() for f in glob.glob(f'{sys.argv[1]}/x{x}.*.err')]
    v.append((math.log(x),math.log(sum(float(a) for a,_ in t)/sum(float(b) for _,b in t))))
(a,b),(c,d)=v[:2] if v[1][1]<=0 else v[1:]
print('%.2g'%(float(sys.argv[2])*math.exp(a-b*(c-a)/(d-b))))
P
 echo "price $(cat $O/price-$SEED)"
fi
# two copies aiming for Tetrises would win exactly half each, from both seats, so the win share less 50 is the gain
if want match; then
 play win $O/win.bin $(cat $O/price-$SEED) 0 $STARTS $O/match-$SEED $O/$SEED.starts
 python3 - $O/match-$SEED <<'P'
import csv,glob,sys,numpy as np
d={}
for f in glob.glob(sys.argv[1]+'/win.*.csv'):
    for r in csv.DictReader(open(f)): d.setdefault(r['start'],[]).append((100*float(r['win']),100*(float(r['win'])-float(r['luck'])),int(r['tetrises']),int(r['rival_tetrises'])))
v=np.array([np.mean(x,0) for x in d.values()]);se=v.std(0)/len(v)**.5
print(f'{len(v)} starts, both seats: wins {v[0:,0].mean():.1f} ± {se[0]:.1f}%, luck out {v[:,1].mean():.1f} ± {se[1]:.1f}%, Tetrises {v[:,2].mean():.2f} v {v[:,3].mean():.2f}')
P
 cat $O/match-$SEED/*.err | grep -o 'move.*' | head -2
fi
