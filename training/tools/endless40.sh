#!/bin/bash
# An endless Tetris-only player held at a 40% Tetris rate, from random weights in one stage (PLAN.md, "An independent start at a 40% Tetris rate").
# usage: endless40.sh starts OUT SEED...   short starts side by side, one thread each, then each one's main well
#        endless40.sh on OUT SEED [TO]     carries one on, four threads, to TO updates (50,000)      Rerun to resume either.
# FROM=both:MODEL begins from another network's weights, one seed at a time (src/steer.c, with RAMP: src/selfprice.c).
# No survivor, no series of prices, no boards from other networks: AIM moves the price on dying by itself (src/selfprice.c), and the
# bank fills from the player's own deaths. EDGE=1 pays 300 for a Tetris outside columns 1 and 10 during the short starts only.
# KEEP (1,000) is how often a network and its averages are saved on the way; the last is always saved, and training is the same.
# TRAINMORE: more compiler flags for the training programs, such as -DOUTCOMES=1 (src/outcomes.h).
# ALL is the whole length (50,000), for a shorter finish. FALL (a quarter of ALL) is how many updates the learning rate falls over at the end. START is their length (4,000 updates). AIM (.4) is the rate to hold. LEAST and GAIN: src/selfprice.c. LOOK (.99) is the discount: .997 looks 333 pieces ahead, not 100. The shape is H/R/C/D (24/36/24/96, 115,670 weights).
set -e
cd "$(dirname "$0")/.."; T=$PWD; what=$1; mkdir -p "$2"; O=$(cd "$2" && pwd); shift 2
H=${H:-24}; R=${R:-36}; C=${C:-24}; D=${D:-96}; first=${START:-4000}; ALL=${ALL:-50000}; B=$O/build
exec 8>"$O/build.lock"; flock 8
if [ ! -e "$B/ok" ]; then
 f="-DROWF=$R -DCOLF=$C -DHID=$D -DSTART=-10 -DFAST=1 -DSWIFT=${SWIFT:-0} -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DLONG_CYCLE=1${LOOK:+ -DDISCOUNT=$LOOK}${TRAINMORE:+ $TRAINMORE}"; mk="make -s ARCH=native CAP=1 WIDTH=$H SPATIAL=1 DELTA=2"
 $mk CFLAGS="$f" BUILD="$B/one" "$B/one/both" "$B/one/selfprice"; $mk CFLAGS="$f -USWIFT -DCENTRED=2" BUILD="$B/edge" "$B/edge/selfprice"
 $mk CFLAGS="$f -DTHREADS=4 -DEXPECT=1 -fopenmp" BUILD="$B/four" "$B/four/selfprice"; touch "$B/ok"
fi
flock -u 8; exec 8>&-
export LOSS=${LOSS:-mean} ADAPT=${ADAPT:-1} AIM=${AIM:-.4} BANK=${BANK:-16} BANK_FROM=own BANK_SAFE=-9 BANK_BOARDS=none
[ $BANK != no ] || unset BANK; [ $ADAPT = 1 ] || unset AIM # parts left out: PLAN.md, "One command, and what each part is worth". BANK=no: no practice near death. LOSS=log. ADAPT=0 PAY=points: the price on dying stays where it starts
train(){ mkdir -p "$O/$2"; ( cd "$O/$2"; exec 9>lock; flock -n 9 || { echo "$2 already running"; exit 1; }; "$1" run "$2" "$3" "$4" ${KEEP:-1000} ${PAY:-1200000} ${FROM:-scratch} >> out 2>&1 ); }
well(){ m=$(ls -t "$O/$1"/model-$1-$2-*.bin 2> /dev/null | head -n1); [ "$m" ] || m=$(ls -t "$O/$1"/final-$1-*.bin | head -n1); v=${m##*-}; v=${v%.bin}; w=$O/$1/well-$2; mkdir -p "$w"
 TETRISES="$w/t" "$B/one/both" play "$m" "$v" 1605 300000 1000000 > "$w/out"; echo "start $1 at $2: price $((v/1200)), $(tail -n1 "$w/out" | awk -F, '{printf "Tetris rate %.1f%%, deaths %d", 400*$10/($7+2*$8+3*$9+4*$10), $5}')"
 python3 tools/tetris_columns.py "$w" "$1=$w/t" | grep "by column" || true; }
case $what in
starts) for s; do [ -e "$O/$s/ended" ] || { train "$B/$([ "$EDGE" ] && echo edge || echo one)/selfprice" "$s" "$first" 0 && touch "$O/$s/ended"; } & done; wait; for s; do well "$s" "$first"; done;;
on) s=$1; to=${2:-$ALL}; fall=0; [ "$to" = $ALL ] && fall=${FALL:-$((ALL/4))}; train "$B/four/selfprice" "$s" "$to" $fall; well "$s" "$to";;
esac
echo "$what ended $(date -u +%H:%M)"
