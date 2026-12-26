#!/bin/bash
# Self-play for several goals with one shared first part (src/together.h), and the same goals each alone as the control. PLAN.md, "One shared first layer".
#   tools/together.sh WORK joint|alone SEED UPDATES STOP START     START: a prefix, START is put after the goal's name: models/shared/GOAL-START.bin. Run again to go on; UPDATES must stay the same, STOP can grow.
# WORK/HOW-sSEED/GOAL/model-N.bin (t340, ten) or model-SEED-N.bin (live), model-SEED-N-772496.bin (long, the 10,000-piece player at that price on dying) are averages over about 1,000 updates. In a joint run their first parts are the same to the last bit, which is checked.
# Rate RATE (.0005), falling to 3% over the last quarter; the first 200 updates are at next to no rate, to fill the optimiser. Legs of LEG (400) updates, each kept in last/ when all goals have ended it.
# GOALS_="t340 ten live" picks the goals; long is the fourth. Needs build/table10.bin for ten.
set -e; mkdir -p "$1"; W=$(cd "$1" && pwd); how=$2 seed=$3 U=$4 stop=$5 from=$6; cd "$(dirname "$0")/.."; T=$PWD; R=${RATE:-.0005}; read -ra G <<< "${GOALS_:-t340 ten live}"
export TEN_TABLE=$T/build/table10.bin PRUNER_NET=$T/models/pruner/tetris-only-1-24000-avg3000-medium.net OMP_NUM_THREADS=1
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DBANDROWS=5 -DWIDTH=16 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=1 -DTOGETHER=1"
P="-DEXPECT=1 -DTRACE=.5f"; B=$W/bin-$U; mkdir -p $B; O=$W/$how-s$seed; exec 9>$O.lock; flock -n 9
if [ ! -x $B/live ]; then for k in plain train; do x="-DDECAY=0"; [ $k = train ] && x="-DDECAY=$((U/4)) -DAVERAGE=1000"
  gcc $F $P $x -DCAP=340 -DTETRIS_ONLY=1 src/pool.c -lm -o $B/t340-$k; gcc $F $P $x -DCAP=100 -DCLOCK=340 -DTEN=1 -DTENQUIT=0 -DRESTART=2 src/pool.c -lm -o $B/ten-$k; done
 gcc $F -DCAP=1 -DSTART=-10 -DAVERAGE=1000 -DSAVE_EVERY=1e9 src/live.c -lm -o $B/live
 gcc $F -DCAP=1 -DSTART=-10 -DLONG_CYCLE=1 -DTETRIS_ONLY=1 -DREBORN=1 -DDISCOUNT=.997 -DDECAY=0 -DAVERAGE=1000 src/selfprice.c -lm -o $B/long; fi
net(){ echo $T/models/shared/$1-$from.bin; }
if [ ! -e $O/last/at ]; then rm -rf $O; mkdir -p $O/last
 for g in ${G[@]}; do mkdir $O/last/$g; [[ $g = l* ]] && continue
  (cd $O/last/$g; TRAIN_RATE=1e-20 $B/$g-plain $seed 4 > /dev/null; rm model-*
   python3 -c 'import sys
n=open(sys.argv[1],"rb").read(); s=bytearray(open("state.bin","rb").read()); k=len(n); s[:4*k]=n*2+bytes(2*k); s[-4:]=bytes(4); open("state.bin","wb").write(bytes(s)+n)
l=open("training.csv").readline(); open("training.csv","w").write(l)' $(net $g)); done
 echo 0 > $O/last/at; fi
at=$(cat $O/last/at)
while [ $at -lt $stop ]; do
 [ $at = 0 ] && to=200 r=1e-20 || to=$((at/${LEG:-400}*${LEG:-400}+${LEG:-400})) r=$R; [ $to -gt $stop ] && to=$stop
 rm -f $O/meeting; ids=() k=0
 for g in ${G[@]}; do mkdir -p $O/$g; cp -r $O/last/$g/. $O/$g/
  (cd $O/$g; [ $how = alone ] || export JOINT=$O/meeting GOALS=${#G[@]} GOAL=$k; export TRAIN_STOP=$to TRAIN_RATE=$r
   if [ $g = live ]; then exec $B/live run $seed $U $((U/4)) 4000 $(net live); elif [ $g = long ]; then LOSS=mean ADAPT=0 exec $B/long run $seed $U $((U/4)) 4000 772496 both:$(net long); else exec $B/$g-train --resume state.bin $U; fi) >> $O/$g.log 2>&1 & ids+=($!); k=$((k+1)); done
 for i in ${ids[@]}; do wait -n ${ids[@]} 2>/dev/null || { kill ${ids[@]} 2>/dev/null || true; echo "a goal failed after update $at" >&2; exit 1; }; done
 for g in ${G[@]}; do cp -r $O/$g/. $O/last/$g/; rm -f $O/last/$g/model-*; done; at=$to; echo $at > $O/last/at; echo "$how s$seed $at $(date -u +%H:%M:%S)"
done
[ $how = alone ] || python3 - $O $seed $at ${G[@]} <<'P'
import sys, glob, numpy as np
O, seed, at, *G = sys.argv[1:]; a = []
for g in G:
    raw = open(f'{O}/last/{g}/' + {'live': f'resume-{seed}.bin', 'long': 'learner.bin'}.get(g, 'state.bin'), 'rb').read(); a.append(raw[24 if g == 'live' else 0:][:207592])
W = np.array([np.frombuffer(x, '<f4') for x in a]); same = (W == W[0]).all(0); print(f'at {at}: {same.sum()} of {len(same)} of the learners\' weights are the same in all goals')
P
