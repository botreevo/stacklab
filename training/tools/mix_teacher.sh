#!/bin/bash
# mix_teacher.sh OUT: OUT/mix plays the mean of networks of the 5x and the normal shape; OUT/distil fits a normal-sized network to it.
# FLAGS="-DTETRIS_ONLY=1" plays and fits for Tetrises only, for networks trained that way. Its points are then 1200 a Tetris, and nes is the NES score.
cd "$(dirname "$0")/.."; O=$1; set -e
B="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DEXPECT=1 -DFAST=1 $FLAGS"
gcc $B -DWIDTH=40 -DROWF=56 -DCOLF=32 -DHID=160 -DDELTA=2 -DCACHES=2 -DPLAY_H=340 -Daverage_load=big_load -Daverage_value=big_value -c fitted/teacher_average.c -o $O/big.o
gcc $B -DWIDTH=16 -DDELTA=2 -DCACHES=8 -DPLAY_H=340 -Daverage_load=small_load -Daverage_value=small_value -c fitted/teacher_average.c -o $O/small.o
objcopy --localize-symbol=race_main $O/big.o; objcopy --localize-symbol=race_main $O/small.o
gcc $B -DWIDTH=16 -DPLAY_H=340 -DRACE=1 fitted/teacher_mix.c $O/big.o $O/small.o -lm -o $O/mix
gcc -O3 -c fitted/teacher_mix.c -o $O/join.o
gcc $B -DWIDTH=16 -DDELTA=0 -DAVERAGE=1 -DRATE=.0001f fitted/distil_zen.c $O/join.o $O/big.o $O/small.o -lm -o $O/distil
