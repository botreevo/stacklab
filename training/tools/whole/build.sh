#!/bin/bash
# Races a player made by tools/simple.sh, as in PLAN.md, "The whole recipe as one command". From training/, with OUT the player's folder:
#   mkdir -p runs-tetris340/NAME; cp tools/whole/* runs-tetris340/NAME/; ln -s OUT runs-tetris340/NAME/run; cd runs-tetris340/NAME
#   ./build.sh; ./prices.sh        # about 20 minutes, with nothing else running. Prices are fixed before any score is seen.
#   ./races.sh                     # 96 blocks, about 80 minutes on four cores. Run it again if it's stopped.
#   python3 gather.py NAME; python3 means.py NAME     # writes results/tetris-full/NAME.csv.gz
# The folder must sit two below training/. The opponents' races come from results/tetris-full/whole-recipe-races.csv.gz.
set -e; to=$(cd "$(dirname "$0")" && pwd); cd "$to/../.."
f="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=1 -DEXPECT=1 -DTETRIS_ONLY=1 -mprefer-vector-width=512"
s="-DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DRACE_H=340 -DMEMO=18 -DWAYS=1024"
gcc $f $s src/race.c -lm -o "$to/crace"                              # the usual network: the record's
gcc $f $s -DCOLF=0 -DRESIDUAL=0 src/race.c -lm -o "$to/rrace"        # rows only
gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 src/luck.c -lm -o "$to/luck"  # for taught seed 1, the judge
