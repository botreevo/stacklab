#!/bin/sh
# Fit the pruning network and the adaptive search table to a network's own values. About 35 minutes on two cores.
# usage, from training/: tools/refit.sh NETWORK OUTDIR "MAKE OPTIONS"      (PYTHON=, LABEL=540, FIT=900, RECORD=420 seconds)
# e.g. tools/refit.sh models/student.bin fit "ARCH=native SPATIAL=1 WIDTH=16 CAP=340 DELTA=2"
# Writes OUTDIR/pruner.net, screen.csv (held-out quality), adaptive.txt and replay.txt.
set -e
net=$(realpath "$1"); mkdir -p "$2"; out=$(realpath "$2"); options=$3; py=${PYTHON:-python3}
make -s $options BUILD="$out/build" "$out/build/prunedata" "$out/build/searchrecord" "$out/build/prunescreen"
"$out/build/prunedata" 777000001 ${LABEL:-540} "$net" > "$out/a.bin" & "$out/build/prunedata" 777000002 ${LABEL:-540} "$net" > "$out/b.bin"; wait
"$out/build/prunedata" 888000001 12 "$net" > "$out/held.bin"
"$py" tools/pruner.py "$out/pruner.net" 16 24 128 ${FIT:-900} 40 "$out/a.bin" "$out/b.bin" > "$out/pruner.log"
"$out/build/prunescreen" "$out/pruner.net" "$out/held.bin" | tee "$out/screen.csv"
export PRUNER_NET="$out/pruner.net"
"$out/build/searchrecord" 990000001 ${RECORD:-420} "$net" > "$out/a.csv" & "$out/build/searchrecord" 990000002 ${RECORD:-420} "$net" > "$out/b.csv"; wait
cd "$out"; "$py" -W ignore "$OLDPWD/tools/adaptive.py" a.csv b.csv > replay.txt
rm -f a.bin b.bin held.bin
