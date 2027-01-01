#!/bin/bash
# The first look of a perfect-ten match, by its written rule, so that the second half starts by itself only if it's needed (PLAN.md, "The title match"):   STORE="python3 PATH/store.py" tools/tenslook.sh KIND FIRST OUT
#   KIND     tenstitle or tensmall, as the parts are called in the store (tools/tensjob.sh). All 12 parts from FIRST have to be there, or it fails and nothing starts
# Leaves OUT/share/next: PLAY if today's rival is ahead by 2.8 errors or less, STOP if by more, or if it's level or behind. The figures are in OUT/share/look.txt and aren't printed.
# The jobs of the second half begin with:   grep -qx PLAY $J/LOOKJOB/share/next || { echo "not needed"; exit 0; }
set -e -o pipefail; kind=$1 first=$2; [ -n "$STORE" ] && [ -n "$3" ]; mkdir -p "$3/share"; O=$(realpath "$3"); cd "$(dirname "$0")/.."; W=$O/parts.tmp; rm -rf $W; mkdir -p $W/g
seq $first 10000 $((first+110000)) | STORE="$STORE" W=$W kind=$kind xargs -P4 -I{} bash -ec '$STORE get w5/$kind-{}.tgz $W/{}.tgz > /dev/null; tar xzf $W/{}.tgz -C $W/g; rm $W/{}.tgz'
for p in today taught; do for x in csv trace; do [ $(ls $W/g/$p-*.$x | wc -l) = 480 ]; done; done
{ echo "First look, $(date -u '+%F %H:%M') UTC. 120,000 deals from $first. STRETCHES=1, which decides:"; STRETCHES=1 python3 tools/tensturdy.py $W/g $first 120000 today taught; echo "The older way:"; python3 tools/tensturdy.py $W/g $first 120000 today taught; } > $O/look.part
python3 - $O/look.part > $O/next.part <<'P'
import sys
line=[l for l in open(sys.argv[1]) if l.startswith('taught less today,')][0];what,gain,se,ci,errors=line.strip().split(',');e=float(gain)/float(se);assert abs(e-float(errors))<.1
print('PLAY' if 0<float(errors)<=2.8 else 'STOP')
P
grep -qx 'PLAY\|STOP' $O/next.part; mv $O/look.part $O/share/look.txt; mv $O/next.part $O/share/next; rm -rf $W; echo LOOKDONE
