#!/bin/bash
# DRAFT, never run, paused 25 December 2026. Known gap: 20,000 steps from random weights make a poor pruner (RESULTS.md, "What less training buys the 40% endless player").
# The 40% endless player, end to end: a player and its search from random weights. Nothing is imported but the code.
#   tools/endless.sh SEED OUT         SEED is any whole number, OUT a new directory. Needs gcc, python3 and numpy, four cores and AVX-512 to be this quick.
# UPDATES=100000 is the whole length: 50000, 19500 or 10000 for a cheaper, shorter-lived player (RECIPE.md has the curve).
# Stop it at any time and run the same line again: it carries on. It also stops by itself, with status 75, before starting anything new once
# MINUTES (40) have gone, so that no call takes two hours:  until tools/endless.sh 7 out; do [ $? = 75 ] || break; done
# The player is OUT/network.bin, pruner.net and price.txt. OUT/play.sh SEED PIECES plays it. OUT/log.csv has the time of every part.
# Steps: 1 self-play, at a price on dying that moves by itself to hold a 40% Tetris rate. 2 a pruner for its search, from its own boards.
# 3 the price that gives 40% with the search on.
set -e
[ $# = 2 ] || { sed -n 3,11p "$0"; exit 2; }
seed=$1; cd "$(dirname "$0")/.."; mkdir -p "$2"; out=$(cd "$2" && pwd)
exec 9> "$out/lock"; flock -n 9 || { echo "already running in $out"; exit 1; }
[ -f "$out/seed" ] || echo "$seed" > "$out/seed"; [ "$(cat "$out/seed")" = "$seed" ] || { echo "$out belongs to seed $(cat "$out/seed")"; exit 1; }
cores=${CORES:-$(nproc)} py=${PYTHON:-python3}; "$py" -c 'import numpy'
# The settings. Only a test of the script itself should change them, UPDATES apart.
updates=${UPDATES:-100000} start=${START:-4000} part=${PART:-10000} label=${LABEL:-600} steps=${STEPS:-20000}; search="3@-16+2x3@-12"
fall=$((updates/4)); flat=$((updates-fall)) # the learning rate falls over the last quarter
shape="-DROWF=36 -DCOLF=24 -DHID=96 -DSTART=-10 -DFAST=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1"; size="ARCH=native CAP=1 WIDTH=24 SPATIAL=1 DELTA=2"
common="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2"

[ -f "$out/log.csv" ] || echo "part,finished,seconds,cores,cpu_seconds" > "$out/log.csv"
cpu(){ times > "$out/cpu"; awk 'NR==2{split($1,a,/[ms]/);split($2,b,/[ms]/);printf "%.0f",60*a[1]+a[2]+60*b[1]+b[2]}' "$out/cpu"; }
SECONDS=0
part(){ # part NAME CORES COMMAND...: does it unless it's done
 local name=$1 n=$2 at=$SECONDS; shift 2; [ -f "$out/done/$name" ] && return
 [ $SECONDS -lt $((60*${MINUTES:-40})) ] || { echo "stopping before $name: run the same line again"; exit 75; }
 echo "$(date -u +%H:%M) $name"; cpu > "$out/cpu0"; "$@" 9>&-; cpu > "$out/cpu1"
 echo "$name,$(date -u +%Y-%m-%dT%H:%M:%SZ),$((SECONDS-at)),$n,$(($(cat "$out/cpu1")-$(cat "$out/cpu0")))" >> "$out/log.csv"; mkdir -p "$out/done"; touch "$out/done/$name"
}
builds(){ make -s $size CFLAGS="$shape -DSWIFT=1 -DLONG_CYCLE=1 -DTHREADS=4 -DEXPECT=1 -fopenmp" BUILD="$out/build" "$out/build/selfprice" "$out/build/both"
 gcc $common $shape -DWIDTH=24 -DCAP=1 -DSWIFT=2 -DLONG_CYCLE=1 -DPRUNED=1 src/endlessprune.c -o "$out/build/labels" -lm -ldl
 gcc $common $shape -DWIDTH=24 -DCAP=1 -DSWIFT=2 -DLONG_CYCLE=1 -DPRUNED=1 src/both.c -o "$out/build/player" -lm -ldl
 gcc $common -ffast-math -fopenmp -DWIDTH=16 -DCAP=340 -DSEARCH=0 src/prunetrain.c -lm -o "$out/build/prunetrain"; }
part build 1 builds

# 1. Self-play. It keeps a bank of its own near-death boards and practises from them. A start whose well settles in the middle lives shorter, so it's thrown away for another.
train(){ mkdir -p "$out/t$1"; ( cd "$out/t$1"; export OMP_NUM_THREADS=$cores LOSS=mean ADAPT=1 AIM=.4 BANK=16 BANK_FROM=own BANK_SAFE=-9 BANK_BOARDS=none; "$out/build/selfprice" run "$1" "$2" "$3" 1000 1200000 scratch >> out 2>&1 ); }
latest(){ m=$(ls -t "$out/t$1"/model-$1-$2-*.bin "$out/t$1"/final-$1-*.bin 2> /dev/null | head -n 1); v=${m##*-}; v=${v%.bin}; [ "$m" ]; }
well(){ latest $1 $start; local w=$out/t$1/well; mkdir -p "$w"; TETRISES="$w/t" "$out/build/both" play "$m" "$v" 1605 300000 1000000 > "$w/out"; if [ -s "$w/t" ]; then "$py" tools/tetris_columns.py "$w" "$1=$w/t" > "$w/columns"; else echo column,tetrises > "$w/shares.csv"; fi
 "$py" - "$w/shares.csv" <<'P' > "$w/edge"
import csv,sys
r=list(csv.DictReader(open(sys.argv[1])));n={int(x['column']):float(x['tetrises']) for x in r};e=n.get(1,0)+n.get(10,0);print(int(e>0 and 2*e>=sum(n.values())))
P
 echo "seed $1: $([ "$(cat "$w/edge")" = 1 ] && echo "well at the edge" || echo "well in the middle, trying another start")"; }
for ((try=0;try<8;try++)); do s=$((seed+1000*try)); part start-$s $cores train $s $start 0; part well-$s 1 well $s; [ "$(cat "$out/t$s/well/edge")" = 1 ] && break; done
[ $try -lt 8 ] || { echo "no start with a well at the edge in 8"; exit 1; }
for ((at=start;at<flat;)); do at=$(((at/part+1)*part)); [ $at -le $flat ] || at=$flat; part train-$at $cores train $s $at 0; done
[ -f "$out/done/finish" ] || part finish $cores train $s $updates $fall
latest $s $updates; [ -f "$out/network.bin" ] || cp "$m" "$out/network.bin"; echo "$v" > "$out/trained-price"

# 2. The pruner. The search values about 170 replies for each board it looks ahead from; this guesses the few that matter, and makes it several times quicker.
export WIDTH=24 SPATIAL=1 DELTA=2 WORKERS=$cores
spells(){ SEEDS=60 PIECES=${SPELLS:-2000000} FLAGS="$shape -DSWIFT=2" WORK=$out/spells "$py" tools/searchlives.py "$out/spells.csv" "$out/network.bin" $v 3@-14.6; "$py" - "$out" <<'P'
import glob,random,sys
random.seed(1);o=[]
for k in range(4):
    f=glob.glob(sys.argv[1]+'/spells/*/*/level%d'%k)
    if f:o+=[','.join(x.split(',')[:2]+['0']) for x in random.choices(open(f[0]).read().splitlines(),k=2000)]
open(sys.argv[1]+'/danger','w').write('\n'.join(o)+'\n')
P
 }
part spells $cores spells
labels(){ for i in $(seq $cores); do PRICE=$v SEARCH=3 SEARCH_ABOVE=-14.6 SEARCHED=1 "$out/build/labels" labels "$out/network.bin" "$out/danger" 7793000$i $label > "$out/learn$i.bin" & p+=($!); done; for i in "${p[@]}"; do wait $i; done; }
part labels $cores labels
teach(){ OMP_NUM_THREADS=$cores UNIT=100 T=10 "$out/build/prunetrain" - "$out/pruner.tmp" 1 $steps .001 0 3 "$out"/learn?.bin > "$out/pruner.log"; mv "$out/pruner.tmp" "$out/pruner.net"; rm "$out"/learn?.bin; }
part pruner $cores teach

# 3. The price on dying. With the search on it's safer, so it can afford a higher price at the same rate.
export PRUNER_NET=$out/pruner.net PRUNE_MASS=.9 PRUNE_BELOW=-10
price(){ PIECES=${PRICE_PIECES:-2000000} FLAGS="$shape -DSWIFT=2 -DPRUNED=1" WORK=$out/prices "$py" tools/endless_price.py "$out/price.csv" "$out/network.bin" $v "$search" > "$out/price.tmp"; tail -n 1 "$out/price.tmp" > "$out/price.txt"
 cat > "$out/play.sh" <<'P'
#!/bin/bash
# play.sh SEED PIECES : endless play with the search. Stops after PIECES.
cd "$(dirname "$0")"; PRUNER_NET=pruner.net PRUNE_MASS=.9 PRUNE_BELOW=-10 SEARCH=3 SEARCH_ABOVE=-16 SEARCH_DEPTH=2 SEARCH_NEXT=3 SEARCH_DEEP_ABOVE=-12 build/player play network.bin $(cat price.txt) $1 $2 1000000
P
 chmod +x "$out/play.sh"; }
part price $cores price
awk -F, 'NR>1{s+=$3;c+=$3*$4;u+=$5}END{printf "done. %.1f hours, %.1f core-hours held, %.1f used\n",s/3600,c/3600,u/3600}' "$out/log.csv"
echo "price $(cat "$out/price.txt"); try $out/play.sh 1 1000000"
