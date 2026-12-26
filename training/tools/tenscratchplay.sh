#!/bin/bash
# Turbo8's reading at 15 or 20 core-hours (PLAN.md, "Perfect tens from random weights: values one piece on"): 20,000 games with today's full search for each network, 4 cores.
#   tools/tenscratchplay.sh OUT NETS NAME...     NETS/NAME.bin; NAME starts with rows, ahead or columns. columns-7 is mirrored. FIRST=50020000 for the second block, GAMES= for fewer. In the order given; finished files are kept: run it again to go on. SHAPE is for tools/tentime.sh; give each shape its own OUT.
set -e; O=$(realpath -m $1); N=$(realpath $2); shift 2; cd "$(dirname "$0")/.."; mkdir -p $O
for n in "$@"; do [ -s $N/$n.bin ]; x=rows; m=; [[ $n != columns* ]] || x=columns; [[ $n != columns-7* ]] || m=m:
 echo "$n $(grep '^today ' tools/tentime.txt | cut -d' ' -f2-)" > $O/$n.txt; SCRATCH=$x SETTINGS=$O/$n.txt MODEL=$m$N/$n.bin tools/tentime.sh $O/$x $n ${FIRST:-50000000} ${GAMES:-20000} 4; echo "$n done $(date -u +%H:%M)"; done
