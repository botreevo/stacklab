#!/bin/bash
# Survival training in the row-and-column shape. Starts whatever is missing, so run it again after a restart:
#   tools/endless.sh DIR SEED...      then   tools/endless.sh DIR wait   to block until a run stops
# Each run carries on from its last save, at most about two minutes back. Constant rate, a copy every 2,000 updates.
set -e
here=$(cd "$(dirname "$0")/.." && pwd); dir=$1; shift; mkdir -p "$dir"; dir=$(cd "$dir" && pwd)
if [ "$1" = wait ]; then
 while :; do for d in "$dir"/s*; do flock -n "$d/lock" true && { echo "stopped: $d"; tail -n2 "$d"/log-*.csv "$d/out"; exit; }; done; sleep 20; done
fi
[ -x "$dir/live" ] || { make -s -C "$here" ARCH=native WIDTH=16 CAP=1 SPATIAL=1 DELTA=2 CFLAGS="-DSTART=-10 -DFAST=1 -mprefer-vector-width=512" BUILD="$dir/build" "$dir/build/live" && cp "$dir/build/live" "$dir/live"; }
for s; do
 mkdir -p "$dir/s$s"; cd "$dir/s$s"; [ -e "model-$s.bin" ] && continue
 setsid nohup flock -n lock ../live run "$s" "${UPDATES:-1000000}" 0 2000 >> out 2>&1 < /dev/null &
done
