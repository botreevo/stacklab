#!/bin/bash
# The app's shown chance of a perfect ten, fitted again to another player, in one go (PLAN.md, "The chance the app shows, fitted again to the best player").   tools/tenrefit.sh WORK FITGAMES TESTGAMES NAME SETTING [OTHER] [CORES]
# FITGAMES and TESTGAMES are folders of 40,000 games by tools/tentime.sh: NAME-FIRST.csv and .trace, with FLOOR=1e-6 or none. OTHER: a second player's games in FITGAMES, on the same deals, for the shape only. SETTING: the player's line in tools/tentime.txt, for its games from untidy, lucky and wrecked boards.
# Environment, as the games were played: MODEL (m: and all), PRUNER_NET, PRUNE, BELIEVE, FLOOR, SCRATCH. NOW=curves.json is what's shown today (app-luck/ten-deep90/curves.json). The pair asked is the app's, ten-ending-2 and ten-ending-4: for others change `says`.
# Makes WORK/curves.json and WORK/result/. About 6 core-hours, nearly all of it for the games from other boards. Finished files are kept: run it again to go on.
set -e; mkdir -p $1/{r,g,u}; export W=$(cd $1 && pwd) A=$(realpath $2) Z=$(realpath $3) N=$4 K=$5 X=$6; C=${7:-4}; cd "$(dirname "$0")/.."; export T=$PWD TEN_TABLE=$PWD/build/table10.bin SEED=83000000000 MARGIN=1 REPLIES=3; [ -s $TEN_TABLE ] || make build/table10.bin
: ${MODEL:=m:$T/models/hundred/ten-ending-4.bin} ${PRUNER_NET:=$T/models/pruner/ten-ending-4-by-chance-1.net} ${PRUNE:=8,.90} ${BELIEVE:=1.5} ${FLOOR:=1e-6} ${NOW:=app-luck/ten-deep90/curves.json}; export MODEL PRUNER_NET PRUNE BELIEVE FLOOR
H="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DTEN=1"; P="$H -DEXPECT=1 -DSURVIVAL=0 -DCACHES=3 -DPRUNER=1 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512"; [ "${SCRATCH:-columns}" = columns ] || P="$P -DCOLF=0 -DRESIDUAL=0"; P="$P $SHAPE"
for p in tenreplay tenspots tentime; do [ -x $W/$p ] || gcc $P src/$p.c -lm -o $W/$p; done
[ -x $W/tenplay ] || gcc $H -DCLOCK=340 -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 -DCACHES=3 -DPRUNER=1 src/tenplay.c -lm -o $W/tenplay
[ -x $W/tenrival ] || gcc $H -DCLOCK=340 -DSPREAD=1 -DFAST=1 -mprefer-vector-width=512 -DCACHES=2 -DSURVIVAL=0 -DRESTART=2 -DEXPECT=1 src/tenrival.c -lm -o $W/tenrival
says(){ [ -s $1.pair ] || { $W/tenrival says models/hundred/ten-ending-2.bin models/shared/teachers/ten-ending-4-mirrored.bin 4 $1 $1.t && mv $1.t $1.pair; }; }; export -f says
# boards to go on from: the first in each game after its untidy or lucky pieces
start(){ o=$W/u/$1; [ -s $o.csv ] && return; env KIND=1 DEPTH=8 SAYS=8 PRUNE=8,.95 PRUNER_NET=$T/models/pruner/tetris-only-1-24000-avg3000-medium.net $4 CLAIMS=$o.claims BOARDS=$o.boards $W/tenplay $2 $3 0 models/hundred/ten-ending-2.bin > $o.t 2> /dev/null; mv $o.t $o.csv; }
U=SLIPS=10,60,.1,.25 L=LUCKY=10,80,1.4691 M=LUCKY=10,80,.5608
start test 83100000 9000 $U; start test2 83109000 9000 $U; start fit 83000000 20000 $U; start ltest 83200000 4500 $L; start ltest2 83204500 1500 $M; start lfit 83210000 4500 $L; start lfit2 83214500 1500 $M
[ -s $W/u/wrecks.spots ] || { python3 tools/tenrefit.py starts $W/u; at=0; for k in test wrecks fit ltest lfit; do $W/tenspots $MODEL $at $W/u/$k.spots < $W/u/$k.txt; at=$((at+100000)); done; }
from(){ o=$W/g/$1-$2; [ -s $o.csv ] && return; read -r n top within s1 two s2 three s3 < <(grep "^$K " tools/tentime.txt); export ONE="$top $within" SHAPE1=$s1; [ -z "$two" ] || export TWO=$two SHAPE2=$s2; [ -z "$three" ] || export THREE=$three SHAPE3=$s3; EACH=1 FROM=$W/u/$1.spots TRACE=$o.trace $W/tentime $2 200 $MODEL > $o.t; mv $o.t $o.csv; }
part(){ o=$W/r/$1; [ -s $o.pair ] && return; if [ $2 = - ]; then k=${1%-*}; FROM=$W/u/$k.spots $W/tenreplay $o $MODEL $(ls $W/g/$k-*.csv | sed 's/.csv$//' | sort -t- -k2n); else $W/tenreplay $o $MODEL $(ls $2/$3-*.csv | sed 's/.csv$//' | sort | sed -n "$4p"); fi; says $o; }; export -f from part
for i in $(seq 1 20 141); do s=$i,$((i+19)); echo fit56-$i $A $N $s; echo test64-$i $Z $N $s; [ -z "$X" ] || echo more-$i $A $X $s; done | xargs -P$C -L1 bash -c 'set -e; part $0 "$@" || exit 255'
{ for k in fit:9600 lfit:4800 test:8600 ltest:4800 wrecks:9800; do for i in $(seq 0 200 ${k#*:}); do echo ${k%:*} $i; done; done; } | xargs -P$C -L1 bash -c 'set -e; from $0 "$@" || exit 255'
for k in fit lfit test ltest wrecks; do echo $k-0 -; done | xargs -P$C -L1 bash -c 'set -e; part $0 "$@" || exit 255'
python3 tools/tenrefit.py fit $NOW $W/curves.json $W/r/fit56- $W/r/fit-0 $W/r/lfit-0 ${X:+-- MORE=$W/r/more-} | tee $W/fit.txt
python3 tools/tenrefit.py test $NOW $W/curves.json $W/result strong=$W/r/test64- untidy=$W/r/test-0 lucky=$W/r/ltest-0 wrecked=$W/r/wrecks-0 | tee $W/test.txt
