#!/bin/bash
# Learning to steer to a target board first, then to play (PLAN.md, "Learning to steer before learning to play"). Rerun to carry on.
# usage: steerfirst.sh OUT SEED [STEER] [PLAY]     13,000 updates of steering, which take as long as 20,000 ordinary ones, then 80,000 of play
# The play is endless40.sh's with the ordinary networks' settings: one thread for its first 4,000 updates, then four. STOP=play ends it after those, STOP=steer before them.
set -e; cd "$(dirname "$0")/.."; mkdir -p "$1"; O=$(cd "$1" && pwd); s=$2; n=${3:-13000}; to=${4:-80000}; w=$O/steer-$s; mkdir -p "$w"
export H=16 R=24 C=16 D=64 SWIFT=1 AVERAGES=1000,3000 ALL=1000000
exec 7>"$O/steer.lock"; flock 7
[ -x "$O/steer" ] || { make -s ARCH=native CAP=1 WIDTH=$H SPATIAL=1 DELTA=2 BUILD="$O/sb" "$O/sb/steer" CFLAGS="-DROWF=$R -DCOLF=$C -DHID=$D -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DLONG_CYCLE=1 -DTHREADS=4 -DEXPECT=1 -fopenmp"; mv "$O/sb/steer" "$O/steer"; }
flock -u 7; exec 7>&-
m=$w/steer-$s-$n.bin
[ -e "$m" ] || (cd "$w"; "$O/steer" train "$s" "$n" 1000)
[ -s "$w/test.csv" ] || { "$O/steer" test "$m" 2000 > "$w/test.part"; mv "$w/test.part" "$w/test.csv"; }
[ -e "$w/player.bin" ] || { "$O/steer" play "$m" "$w/player.part" "$s" blank; mv "$w/player.part" "$w/player.bin"; }
[ "$STOP" != steer ] || exit 0
export FROM=both:$w/player.bin RAMP=1000
[ -e "$O/$s/ended" ] || tools/endless40.sh starts "$O" "$s" | tee "$w/start"
[ "$STOP" ] || tools/endless40.sh on "$O" "$s" "$to"
