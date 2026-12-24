#!/bin/bash
# The simplest recipe, end to end: a player and its search from random weights. Nothing is imported but the code.
#   tools/simple.sh SEED OUT          SEED is any whole number, OUT a new directory. Needs gcc, python3, numpy and torch, and AVX-512 to be this quick.
# Stop it at any time and run the same line again: it carries on from the last finished part. It also stops by itself, with status 75,
# before starting anything new once MINUTES (40) have gone, so that no call takes two hours:  until tools/simple.sh 7 out; do [ $? = 75 ] || break; done
# The player is OUT/network.bin, pruner.net, table.txt and price.txt. OUT/play.sh BLOCK plays 256 races with it. OUT/log.csv has the time of every part.
# PIECES=1000 makes a player for races of 1,000 pieces in place of 340: practice, search and playouts are all of that length, and nothing else changes.
# Steps: 1 self-play. 2 the search's pruner and stopping table, from the network's own boards. 3 the network's own games played out from
# its close calls. 4 a fit to those, through the search. 5 a price that makes the search look at EVALS boards a move.
set -e
[ $# = 2 ] || { sed -n 2,10p "$0"; exit 2; }
seed=$1; cd "$(dirname "$0")/.."; here=$PWD; mkdir -p "$2"; out=$(cd "$2" && pwd)
exec 9> "$out/lock"; flock -n 9 || { echo "already running in $out"; exit 1; }
[ -f "$out/seed" ] || echo "$seed" > "$out/seed"; [ "$(cat "$out/seed")" = "$seed" ] || { echo "$out belongs to seed $(cat "$out/seed")"; exit 1; }
[ -f "$out/pieces" ] || echo ${PIECES:-340} > "$out/pieces"; [ "$(cat "$out/pieces")" = "${PIECES:-340}" ] || { echo "$out is for races of $(cat "$out/pieces") pieces"; exit 1; }
cores=${CORES:-$(nproc)} py=${PYTHON:-python3}; "$py" -c 'import numpy, torch' || { echo "PYTHON must have numpy and torch"; exit 1; }
# The settings. Only a test of the script itself should change them.
pieces=${PIECES:-340} updates=${UPDATES:-105600} part=${PART:-4800} chunks=${CHUNKS:-260} steps=${STEPS:-3000} evals=${EVALS:-1380}
export LABEL=${LABEL:-300} PRUNER_STEPS=${PRUNER_STEPS:-19250} RECORD=${RECORD:-300}

swift=; if grep -q avx512f /proc/cpuinfo; then swift="-DFAST=1 -DSWIFT=1 -mprefer-vector-width=512"; else echo "no AVX-512: this will take several times as long"; fi
rows="-DTETRIS_ONLY=1 -DCOLF=0 -DRESIDUAL=0" # paid for Tetrises only; reads the board by rows only
size="ARCH=native SPATIAL=1 WIDTH=16 CAP=$pieces DELTA=2"; common="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=$pieces -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DEXPECT=1 $rows $swift"
search="-DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DRACE_H=$pieces -DMEMO=18"; [ -z "$swift" ] || search+=" -DWAYS=1024"

[ -f "$out/log.csv" ] || echo "part,finished,seconds,cores,cpu_seconds" > "$out/log.csv"
cpu(){ times > "$out/cpu"; awk 'NR==2{split($1,a,/[ms]/);split($2,b,/[ms]/);printf "%.0f",60*a[1]+a[2]+60*b[1]+b[2]}' "$out/cpu"; }
SECONDS=0
part(){ # part NAME CORES COMMAND...: does it unless it's done
 local name=$1 n=$2 at=$SECONDS; shift 2; [ -f "$out/done/$name" ] && return
 [ $SECONDS -lt $((60*${MINUTES:-40})) ] || { echo "stopping before $name: run the same line again"; exit 75; }
 echo "$(date -u +%H:%M) $name"; cpu > "$out/cpu0"; "$@" 9>&-; cpu > "$out/cpu1"
 echo "$name,$(date -u +%Y-%m-%dT%H:%M:%SZ),$((SECONDS-at)),$n,$(($(cat "$out/cpu1")-$(cat "$out/cpu0")))" >> "$out/log.csv"; mkdir -p "$out/done"; touch "$out/done/$name"
}
all(){ for p in $(jobs -p); do wait $p; done; }

# 1. Self-play for Tetrises from random weights, at a constant rate. The network kept is the average over about the last 1,000 updates.
builds(){ make -s $size CFLAGS="-DEXPECT=1 -DRATE=.0005f -DAVERAGE=1000 -DNESFIRST=1000 -DSURVIVAL=0 -DTHREADS=4 -fopenmp $rows $swift" BUILD="$out/build" "$out/build/train"
 gcc $common $search src/race.c -lm -o "$out/build/player"; gcc $common $search src/revalue.c -lm -o "$out/build/revalue"; gcc $common $search src/leaves.c -lm -o "$out/build/leaves"; gcc $common fitted/searchfit.c -lm -o "$out/build/searchfit"; }
train(){ # train TO [STEER]: from the last saved state, in a copy, so that a stop loses at most one part
 rm -rf "$out/work"; if [ -d "$out/state" ]; then cp -r "$out/state" "$out/work"; else mkdir "$out/work"; fi
 ( cd "$out/work"; export OMP_NUM_THREADS=$cores TRAIN_STOP=$1; if [ -f state.bin ]; then "$out/build/train" --resume state.bin $updates; else "$out/build/train" $seed $updates; fi > progress.txt ) || { echo "training stopped: $(tail -n 1 "$out/work/progress.txt"). If it collapsed, try another seed."; return 1; }
 if [ -n "$2" ]; then "$py" tools/mirror_state.py "$out/work/state.bin" "$out/work/state.bin" 16 24 0 64 --if-left > "$out/side.txt" && touch "$out/steered" || [ $? = 3 ]; cat "$out/side.txt"; fi
 rm -rf "$out/old"; [ ! -d "$out/state" ] || mv "$out/state" "$out/old"; mv "$out/work" "$out/state"; rm -rf "$out/old"
}
[ -d "$out/state" ] || [ ! -d "$out/old" ] || mv "$out/old" "$out/state" # stopped between the two moves
part build 1 builds
# Once the well has settled on a side, a left one is turned to the right, which scores more.
at=2400; part train-$at $cores train $at steer
while [ ! -f "$out/steered" ] && [ $((2*at)) -lt $updates ]; do at=$((at+400)); part train-$at $cores train $at steer; done
while [ $at -lt $updates ]; do at=$(((at/part+1)*part)); [ $at -le $updates ] || at=$updates; part train-$at $cores train $at; done
self=$out/state/model-$updates.bin

# 2. The search's own pruner and stopping table.
part search $cores env PRUNER_THREADS=$cores FLAGS="$rows $swift" PYTHON="$py" tools/refit.sh "$self" "$out/search" "$size"

# 3. The network plays its own races. At every fourth move with a close call it plays each choice out, 6 times for 10 pieces.
export PRUNER="$out/search/pruner.net" TABLE="$out/search/adaptive.txt"
labels(){ PIECES=$pieces NET="$self" SHAPE="-DCOLF=0 -DRESIDUAL=0" SWIFT=$([ -z "$swift" ] && echo 0 || echo 1) tools/playout_labels.sh "$out/playouts" $1 $2 $cores; }
for ((i=1;i<=chunks;i+=65)); do j=$((i+64)); [ $j -le $chunks ] || j=$chunks; part playouts-$j $cores labels $((60100+i)) $((60100+j)); done

# 4. A fit to those playouts, through the search: the boards behind each value are moved, not the value itself.
fit(){ local w=$out/fit; mkdir -p "$w"; [ $(ls "$out"/playouts/*.csv | wc -l) = $chunks ]; export PRUNE=99,.8 PRICE=.01 PRUNER_NET=$PRUNER ADAPT=$TABLE
 cat "$out"/playouts/*.csv > "$w/raw"; awk -F, -v n=$(wc -l < "$w/raw") -v o="$w/part" '$5==0&&NR>(p+1)*n/4{p++}{print>(o p+0)}' "$w/raw" # four parts, cut between positions
 for p in 0 1 2 3; do { "$out/build/revalue" "$self" < "$w/part$p" > "$w/v$p" && "$out/build/leaves" "$self" < "$w/v$p" > "$w/l$p"; } & done; all
 cat "$w"/v[0-3] > "$w/labels.txt"; cat "$w"/l[0-3] > "$w/labels.leaves"; rm "$w"/raw "$w"/part? "$w"/v? "$w"/l?
 awk -F, '$5==0{n++}n>200{exit}{print}' "$w/labels.txt" > "$w/few"; "$out/build/leaves" "$self" < "$w/few" > "$w/few.leaves" # only for the log
 SQUARES=1 CHOICE=0 RATE=3e-4 HOLD=.03 LEVEL=.1 FREE=1 MARK=10 EVERY=750 "$out/build/searchfit" 1 $steps "$self" "$w/network.bin" "$w/labels.txt" "$w/few" "$w/labels.leaves" "$w/few.leaves" > "$w/log.txt"
 rm "$w/labels.leaves" "$w/few.leaves"; cp "$w/network.bin" "$out/network.bin"; cp "$PRUNER" "$out/pruner.net"; cp "$out/search/three.txt" "$out/table.txt"; }
part fit $cores fit

# 5. The price of a look: how many points a deeper look must promise. Lower means more boards a move, and more time.
price(){ CORES=$cores "$py" tools/simple_price.py "$out" $evals > "$out/price.tmp"; tail -n 1 "$out/price.tmp" > "$out/price.txt"
 cat > "$out/play.sh" <<'P'
#!/bin/bash
# play.sh BLOCK [LAST] : 256 races a block. block,race,points,topped,tetrises,lines,pieces,nes; time a move on the error output.
cd "$(dirname "$0")"; PRUNE=99,.8 PRUNER_NET=pruner.net ADAPT=table.txt PRICE=${PRICE:-$(cat price.txt)} build/player $1 ${2:-$1} network.bin
P
 chmod +x "$out/play.sh"; }
part price $cores price
awk -F, 'NR>1{s+=$3;c+=$3*$4;u+=$5}END{printf "done. %.1f hours, %.1f core-hours held, %.1f used\n",s/3600,c/3600,u/3600}' "$out/log.csv"
echo "price $(cat "$out/price.txt"); try $out/play.sh 40"
