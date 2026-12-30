#!/bin/bash
# Perfect-ten players compared over one stretch of the game, from saved boards (PLAN.md, "What's left for target A").
#   tools/tenlast.sh boards N        4,000 games of the best player from deal 102,000,000, saved at N (25, 50, 75) to come: runs-ten/last/boardsN
#   tools/tenlast.sh play NAME MODEL PLAYER...      the 8,000 games on from boards25 by MODEL (m: before the path if its well is on the left) with these searches: NAME.0 to NAME.39 (tools/tenlast.py)
#   tools/tenlast.sh stretch NAME N DRAWS PLAYER    from N to come, 25 pieces of PLAYER against today's: NAME.0 to NAME.39 (tools/tenstretch.py)
#   LATE=11 before `play`: MODEL is FIRST,SECOND, and SECOND is asked with 11 to come or fewer
#   FROM=deal EACH=games a part TAG=name before `boards`: other deals, saved as boardsNname; BOARDS=boardsNname before `play` plays from them
# Players are the from:setting lines of results/tens/last/stretches.txt. On four cores (CORES). Finished parts are kept, so run it again after a stop. MINUTES=n starts no part after n minutes. Prints no scores. Needs build/table10.bin.
cd "$(dirname "$0")/.."; L=runs-ten/last; mkdir -p $L; S=results/tens/last/stretches.txt BEST=models/hundred/ten-candidate-1.bin TODAY=deep80-12-85-t80-last
export BELIEVE=10 FLOOR=1e-6 PRUNE=8,.85 PRUNER_NET=$PWD/models/pruner/ten-ending-4-by-chance-1.net MARGIN=1 REPLIES=3 TEN_TABLE=$PWD/build/table10.bin
[ -x $L/tool ] || gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DEXPECT=1 -DSURVIVAL=0 -DCACHES=3 -DTEN=1 -DPRUNER=1 -DFAST=1 -DSWIFT=1 -DONE_OF -mprefer-vector-width=512 -o $L/tool src/tenlast.c -lm || exit 1
all(){ local name=$1; shift; for w in $(seq 0 $((${CORES:-4}-1))); do for i in $(seq $w ${CORES:-4} 39); do [ $SECONDS -gt $((60*${MINUTES:-100000})) ] && break; [ -e $L/$name.$i ] || { "$@" $i > $L/part-$name.$i && mv $L/part-$name.$i $L/$name.$i; }; done & done; wait; [ $(ls $L/$name.* | wc -l) = 40 ] || { echo "$name: $(ls $L/$name.* | wc -l) of 40 parts, run it again"; exit 1; }; }
save(){ AT=$N $L/tool save $((${FROM:-102000000}+${EACH:-100}*$1)) ${EACH:-100} $S $TODAY $BEST; }
play(){ PART=$1,40 $L/tool play $L/${BOARDS:-boards25} ${DRAWS:-8000} $S $MODEL $PLAYERS; }
stretch(){ PART=$1,40 $L/tool stretch $L/boards$N $DRAWS $S $BEST $TODAY $PLAYER $((N-25)) ${AGAIN:-8}; }
case $1 in
 boards) N=$2; all b$N$TAG save; for i in $(seq 0 39); do cat $L/b$N$TAG.$i; done > $L/boards$N$TAG;;
 play) NAME=$2 MODEL=$3; shift 3; PLAYERS=$*; all $NAME play;;
 stretch) NAME=$2 N=$3 DRAWS=$4 PLAYER=$5; all $NAME stretch;;
 *) sed -n 2,8p tools/tenlast.sh;;
esac
