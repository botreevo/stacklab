#!/bin/bash
# Teaches a perfect-ten network the exact ending as ten-ending-2.bin was taught it, about 65 minutes on one core:   tools/tenending.sh NET OUT      writes OUT.bin
# LATE: a folder with the late boards, made here if they aren't there (about 6 minutes on four cores). Needs build/table10.bin. A stopped second stage starts again.
set -e; net=$(realpath $1); o=$(realpath -m $2); cd "$(dirname "$0")/.."; L=$(realpath -m ${LATE:-build/late}); mkdir -p $L; export TEN_TABLE=$PWD/build/table10.bin PRUNER_NET=$PWD/models/pruner/tetris-only-1-24000-avg3000-medium.net TENNET=$net
F="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DCLOCK=340 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DSPREAD=1 -DKNOWNI=1 -DCACHES=3"
gcc $F -DTETRIS_ONLY=1 $FLAGS src/endfit.c -lm -o $o.fit; gcc $F -DEVENLY=1 -DTEN=1 -DPRUNER=1 src/tenplay.c -lm -o $o.play; export o L
printf '%s\n' 35000000 35200000 35400000 35500000 | xargs -P4 -I{} bash -c '[ -s $L/{}.bin ] || { LATE=$L/{}.part $o.play {} 100000 0 models/hundred/ten-18000-avg1000.bin > /dev/null && mv $L/{}.part $L/{}.bin; }'
B="$L/35000000.bin $L/35200000.bin $L/35400000.bin $L/35500000.bin" # the last is held out
[ -s $o-1.bin ] || NINE=1 NEAR=1 SHARE=.1 WEIGHT=1 TRAIN_RATE=.0005 $o.fit 6 12000 $o-1.bin $B > $o-1.log 2>&1
FROM=$o-1.bin NINE=2 NEAR=1 SHARE=.2 WEIGHT=1.5 TRAIN_RATE=.0004 EVERY=2000 $o.fit 7 12000 $o-2.bin $B > $o-2.log 2>&1
python3 -c "import sys,numpy as np; o=sys.argv[1]; np.mean([np.fromfile(f,'<f4').astype('f8') for f in (o+'-2.bin-8000.bin',o+'-2.bin-10000.bin',o+'-2.bin')],0).astype('<f4').tofile(o+'.bin')" $o
