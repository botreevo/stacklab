#!/bin/bash
# The perfect-ten recipe in one command, from random weights (PLAN.md, "Perfect tens in one command"):   tools/tenone.sh all OUT SEED...
# Each network has one core. Three stages, and a twin that has ordinary training in place of the last:
#   trunk     9,600 updates of Tetrises in 100 pieces, then perfect tens by ordinary self-play to 66,000. About 10 core-hours
#   lessons   26,000 more that learn from what the search works out. About 5 core-hours. This is the recipe's network
#   twin      56,000 more of ordinary self-play from the same trunk, which cost about the same
# Parts of it, for jobs:
#   tenone.sh trunk OUT SEED...               leaves OUT/share/trunk-SEED.bin, its well turned to the right, which is the side the pruner knows
#   tenone.sh lessons|twin OUT TRUNKS SEED... TRUNKS: the folder with trunk-SEED.bin. Leaves OUT/share/lessons-SEED.bin or twin-SEED.bin
#   tenone.sh play OUT FIRST GAMES NET...     whole games by the best player's search, the network alone to the last piece. To OUT/share, as tools/tensturdy.py reads them. Prints no score
# Not made here: the pruner, which was fitted to an earlier network's landings, and the settings of the search. The ending's table is worked out, not learned.
# Run it again to go on: at most LEG (1,000) updates are lost, and finished files of 250 games are kept. It ends at a number of updates, never of hours, so machines of different speed train the same networks. Needs AVX-512.
# UPDATES="9600 66000 26000 56000" are the ends of the stages. TRAINMORE adds compiler flags to all stages but the first.
set -e -o pipefail; kind=$1; mkdir -p "$2/share"; export O=$(realpath "$2"); shift 2; [ "$kind" != lessons ] && [ "$kind" != twin ] || { TRUNKS=$(realpath "$1"); shift; }; export TRUNKS
if [ "$kind" = play ]; then first=$1 games=$2; shift 2; nets=$(realpath "$@"); fi
cd "$(dirname "$0")/.."; export T=$PWD; [ -s build/table10.bin ] || make build/table10.bin
read -r U1 U2 U3 U4 <<< "${UPDATES:-9600 66000 26000 56000}"; export U1 U2 U3 U4 LEG=${LEG:-1000} TEN_TABLE=$T/build/table10.bin OMP_NUM_THREADS=1
F="-std=gnu11 -O3 -march=native -fopenmp-simd -mprefer-vector-width=512 -Isrc -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DEXPECT=1 -DSURVIVAL=0 -DFAST=1 -DSWIFT=1"
N="$F -DAVERAGE=1000 -DTEN=1 -DTENQUIT=0 -DRESTART=2 -DTRACE=.5f -DRATE=.001f $TRAINMORE"
make_(){ [ -x $O/$1 ] || { gcc "${@:2}" -lm -o $O/$1.x; mv $O/$1.x $O/$1; }; } # programs aren't stored with a job
train(){ # NAME SEED PROGRAM FROM END: legs of LEG updates in a folder of its own outside OUT, and OUT keeps the newest state only
 local n=$1-$2 k=$O/kept w at=0 to; mkdir -p $k; [ ! -s $k/$n.done ] || return 0; w=$(mktemp -d)
 for f in $(ls $k | sed -n "s/^$n-\([0-9]*\)\.bin$/\1/p"); do [ ! -s $k/$n-$f.csv ] || [ $f -le $at ] || at=$f; done
 cd $w; while [ $at -lt $5 ]; do to=$((at+LEG)); [ $to -le $5 ] || to=$5
  if [ $at = 0 ]; then env ${4:+FROM="$4"} $O/$3 $2 $to >> out 2>&1; else cp $k/$n-$at.bin state.bin; cp $k/$n-$at.csv training.csv; $O/$3 --resume state.bin $to >> out 2>&1; fi || { tail -n 5 out; return 1; }
  cp training.csv $k/$n-$to.csv.part; mv $k/$n-$to.csv.part $k/$n-$to.csv; cp state.bin $k/$n-$to.bin.part; mv $k/$n-$to.bin.part $k/$n-$to.bin; [ $at = 0 ] || rm -f $k/$n-$at.*
  [ $to -lt $5 ] || { cp model-$5.bin $k/$n.net.part; mv $k/$n.net.part $k/$n.net; }; rm -f model-*.bin; at=$to; done
 awk 'NR==1||NR%50==0' $k/$n-$5.csv > $O/share/$n.csv; echo "$n: $5 updates, $(tail -n1 $k/$n-$5.csv | awk -F, '{printf "%.2f",$2/3600}') core-hours, $(date -u +%H:%M)"; echo done > $k/$n.done; rm -f $k/$n-$5.bin; cd $T; rm -r $w; }
trunk(){ local s=$1 k=$O/kept side; [ ! -s $O/share/trunk-$s.bin ] || return 0
 train tetrises $s tetrises "" $U1; PRUNER_NET=$T/models/pruner/tetris-only-1-24000-avg3000-medium.net train tens $s ordinary $k/tetrises-$s.net $U2
 side=$($O/side 100 $k/tens-$s.net | tail -n1 | awk -F, '{print ($(NF-1)>$NF)?"left":"right",$(NF-1),$NF}'); echo "trunk-$s has its well on the $side"
 if [ "${side%% *}" = left ]; then python3 tools/tenturn.py $k/tens-$s.net $k/turned-$s.part same; mv $k/turned-$s.part $O/share/trunk-$s.bin; else cp $k/tens-$s.net $k/turned-$s.part; mv $k/turned-$s.part $O/share/trunk-$s.bin; fi; }
after(){ local p=ordinary e=$U4; [ $1 = twin ] || { p=searching; e=$U3; }; [ ! -s $O/share/$1-$2.bin ] || return 0
 PRUNER_NET=$T/models/pruner/ten-ending-4-by-chance-1.net BELIEVE=10 RAMP=200 TENSEARCH_AS="3 1 .5,1,.5,1" train $1 $2 $p $TRUNKS/trunk-$2.bin $e; cp $O/kept/$1-$2.net $O/kept/$1-$2.part; mv $O/kept/$1-$2.part $O/share/$1-$2.bin; }
each(){ local p=() s r=0; for s in "${@:2}"; do (set -e; $1 $s) & p+=($!); while [ $(jobs -rp | wc -l) -ge 4 ]; do sleep 5; done; done; for s in "${p[@]}"; do wait $s || r=1; done; return $r; }
lessons(){ after lessons $1; }; twin(){ after twin $1; }
if [ $kind = trunk ] || [ $kind = all ]; then make_ tetrises $F -fopenmp -DAVERAGE=1000 -DTHREADS=4 -DTETRIS_ONLY=1 -DNESFIRST=1000 -DRATE=.0005f src/pool.c; make_ ordinary $N src/pool.c
 make_ side -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DTEN=1 -DPLAY_H=100 -DCACHES=3 -DCLOCK=100 -DEXPECT=1 -DSURVIVAL=0 src/orientation.c; each trunk "$@"; fi
[ $kind != all ] || TRUNKS=$O/share
if [ $kind = lessons ] || [ $kind = all ]; then make_ searching $N -DTENSEARCH=1 -DTENLESSON=1 src/pool.c; each lessons "$@"; fi
if [ $kind = twin ] || [ $kind = all ]; then make_ ordinary $N src/pool.c; each twin "$@"; fi
if [ $kind = play ]; then make_ tentime $F -DCACHES=3 -DTEN=1 -DPRUNER=1 src/tentime.c; mkdir -p $O/games
 export MARGIN=1 PRUNE=8,.85 REPLIES=3 BELIEVE=10 FLOOR=1e-6 TABLE=10 LASTDEEP=1 PRUNER_NET=$T/models/pruner/ten-ending-4-by-chance-1.net SETTINGS=$T/tools/tentime.txt SPLIT=$(grep '^deep80-12-85-t80-last ' tools/tentime.txt | cut -d' ' -f2); [ -n "$SPLIT" ]
 one(){ o=$O/games/$(basename $2 .bin)-$1; [ -s $o.csv ] && return; TRACE=$o.trace.t $O/tentime $1 250 $2 > $o.t && [ $(wc -l < $o.t) = 251 ] && mv $o.trace.t $o.trace && mv $o.t $o.csv || { echo "FAILED $2 $1" >&2; exit 255; }; }; export -f one
 for((d=first;d<first+games;d+=250)); do for n in $nets; do echo $d $n; done; done | xargs -P4 -L1 bash -c 'one $0 $1'; cp $O/games/*.csv $O/games/*.trace $O/share/; fi
echo "TENONE $kind DONE $(date -u +%H:%M)"
