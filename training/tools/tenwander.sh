#!/bin/bash
# A perfect-ten network whose training games wander (PLAN.md, "Perfect tens: training games that wander"), for seeds that never get off the ground with it from the start: 3,000 ordinary updates of tens first, then wandering to 66,000.
#   tools/tenwander.sh OUT SEED      run it again to go on after a stop. OUT must have no tens of that seed yet; its Tetrises (columns-SEED/tetris) are kept
set -e; mkdir -p $1; O=$(realpath $1) s=$2; cd "$(dirname "$0")/.."; d=$O/columns-$s
[ -s $d/late ] || { [ -x $d/tens ] || [ ! -d $d ] || rm -f $d/tens; STEP=1000 LAST=3000 tools/tenscratch.sh $O $s 40 columns; [ $(tail -n1 $d/training.csv | cut -d, -f1) = 3000 ]; mv $d/tens $d/tens-plain; echo x > $d/late; }
TENS="-DCLUMSY=50 -DCLUMSYNEAR=.7f" KEEP=66000 LAST=66000 tools/tenscratch.sh $O $s 40 columns
