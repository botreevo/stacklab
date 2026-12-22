#!/bin/bash
# Training with a price on dying that finds its own level (src/selfprice.c). Starts whatever is missing, so run it
# again after a restart:   tools/selfprice.sh DIR ARM:SEED...     then   tools/selfprice.sh DIR wait   to block until
# a run finishes or stops. SHAPE=rc is the row-and-column shape: give it a DIR of its own. Arms are LOSS-FROM, then -fixedV, -riskyN, -traceP (percent) and -bankN if wanted: LOSS is log or mean, FROM is scratch,
# survivor, 1e8, 3e8 or rc50k (models/tetris-rc-50000-1.bin) or file (the network FROM names, both outputs kept), V is a fixed price in Tetrises, and N is jumps to risky boards an update.
# -correctN (percent) weights boards by how much rarer they are in ordinary play. -bankN gives N of the 64 games to live.c's bank of the player's own near-death boards. It starts from BANK_BOARDS. UPDATES (15400) sets the length; the rate falls over the last quarter.
set -e
here=$(cd "$(dirname "$0")/.." && pwd); dir=$1; shift; mkdir -p "$dir"; dir=$(cd "$dir" && pwd)
updates=${UPDATES:-15400}
shape=(WIDTH=32); extra=; [ "$SHAPE" = rc ] && { shape=(WIDTH=16 SPATIAL=1 DELTA=2); extra='-DFAST=1 -mprefer-vector-width=512'; }
if [ "$1" = wait ]; then
 while :; do for d in "$dir"/*-s*/; do [ -e "$d/told" ] && continue
  flock -n "$d/lock" true && { touch "$d/told"; echo "ended: $d"; ls "$d" | grep final || echo "NOT FINISHED"; tail -n1 "$d"/log-*.csv; cat "$d/out"; exit; }; done; sleep 10; done
fi
[ -x "$dir/selfprice" ] || { make -s -C "$here" ARCH=native CAP=1 "${shape[@]}" CFLAGS="-DSTART=-10 -DTETRIS_ONLY=1 -DLONG_CYCLE=1 $extra" BUILD="$dir/build" "$dir/build/selfprice" && cp "$dir/build/selfprice" "$dir/selfprice"; }
for x; do
 arm=${x%:*}; seed=${x#*:}; IFS=- read -r loss from rest <<< "$arm"; v=; risky=0; trace=0; bank=; correct=0
 for o in ${rest//-/ }; do case $o in fixed*) v=${o#fixed};; risky*) risky=${o#risky};; trace*) trace=0.${o#trace};; bank*) bank=${o#bank};; correct*) correct=$(printf 0.%02d $((10#${o#correct}))); [ "${o#correct}" = 100 ] && correct=1;; *) echo "what is $o?"; exit 1;; esac; done
 case $from in scratch) f=scratch;; survivor) f=survivor:$here/models/survive-low-$seed.bin;; rc50k) f=both:$here/models/tetris-rc-50000-1.bin;; file) f=both:$(cd "$(dirname "${FROM:?}")" && pwd)/$(basename "$FROM");; *) f=both:$here/models/both-$from.bin;; esac
 adapt=1; [ -n "$v" ] && adapt=0
 d=$dir/$arm-s$seed; mkdir -p "$d"; cd "$d"; ls final-* > /dev/null 2>&1 && continue
 rm -f told
 env ${bank:+BANK=$bank BANK_FROM=own BANK_SAFE=${BANK_SAFE:--9} BANK_BOARDS=${BANK_BOARDS:?}} CORRECT=$correct TRACE=$trace RISKY=$risky LOSS=$loss ADAPT=$adapt setsid nohup flock -n lock "$dir/selfprice" run "$seed" "$updates" $((updates/4)) $((updates/1000*100)) "$((1200*${v:-20000}))" "$f" >> out 2>&1 < /dev/null &
done
sleep 1
