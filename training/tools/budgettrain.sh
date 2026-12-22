#!/bin/bash
# A player and a modifier trained together (src/both.c with BUDGETS), or its control with every budget 0.
#   tools/budgettrain.sh DIR SHAPE V SEED FROM ARM [UPDATES]
# SHAPE is cHID or sWIDTH-ROWF-COLF-HID, V a life's worth in Tetrises, FROM a network of that shape with both outputs.
# ARM is control, modified (half the training games have no budget), zeroP (P% of them have none) or only (only the player's
# weights for the budget learn, and 20% of games have none).
# The modifier learns alone for 500 updates, then the player learns too, for UPDATES (3900). The rate falls over the last
# quarter of all. Resumes: run it again after a restart. Leaves model-, modifier- and log-SEED in DIR/SHAPE/vV-ARM-sSEED,
# with copies every 1,000 updates.
set -e
here=$(cd "$(dirname "$0")/.." && pwd); mkdir -p "$1"; dir=$(cd "$1" && pwd); shape=$2 v=$3 seed=$4 from=$(realpath "$5") arm=$6 n=$((500+${7:-3900}))
flags="-DSTART=-10 -DTETRIS_ONLY=1 -DLONG_CYCLE=1 -DBUDGETS=25"
case $shape in
 c*) make=(WIDTH=${shape#c}); flags+=" -DCOLUMNS=3 -DBUMPS=0";;
 s*) IFS=- read -r w r c h <<< "${shape#s}"; make=(WIDTH=$w SPATIAL=1 DELTA=2); flags+=" -DROWF=$r -DCOLF=$c -DHID=$h"; [ $((h%16+r%2+c%2)) = 0 ] && flags+=" -DFAST=1 -mprefer-vector-width=512";;
esac
bin=$dir/$shape.both; exec 9> "$bin.lock"; flock 9
[ -x "$bin" ] || { make -s -C "$here" ARCH=native CAP=1 "${make[@]}" CFLAGS="$flags" BUILD="$bin.build" "$bin.build/both"; cp "$bin.build/both" "$bin"; }
flock -u 9; exec 9>&-
export BUDGET_RULE=${BUDGET_RULE:-rarer} LOSS=mean FROM_BOTH=1 MODIFIER_FIRST=500; unset BANK TILT MODIFIER
case $arm in modified) export BUDGET_ZERO=.5;; control) export BUDGET_ZERO=1 MODIFIER_LEARNS=0;; zero*) export BUDGET_ZERO=.${arm#zero};; only) export BUDGET_ZERO=.2 BUDGET_ONLY=1;; *) echo "no arm $arm"; exit 2;; esac
d=$dir/$shape/v$v-$arm-s$seed; mkdir -p "$d"; cd "$d"
[ -f model-$seed.bin ] || flock -n lock "$bin" run "$seed" $n $((n/4)) 1000 $((1200*v)) "$from" >> out 2>&1
