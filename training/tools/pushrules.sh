#!/bin/bash
# Ways of dealing luck in the 130-line game, each at several strengths on the same draws: PLAN.md, "How to spend push in points games". Resumes. Read by tools/pushrules.py.
#   tools/pushrules.sh OUT [GAMES] [FIRST]
set -e; cd "$(dirname "$0")/.."; mkdir -p $1; export O=$(cd $1 && pwd) N=${2:-500} F=${3:-800000} NES=$PWD/app/nes-value.weights TETRIS=$PWD/app/record-value.weights
[ -x $O/pushapp ] || gcc -std=gnu11 -O3 -march=native -ffast-math -w -Isrc src/pushapp.c -lm -o $O/pushapp
one(){ # NAME STRENGTH FIRST
 f=$O/$1.$2.$3; [ -s $f.csv ] && return; case $1 in tetris*) export WORTH=tetrises;; esac; case $1 in *cost*) export RULE=cost;; esac; case $1 in *each*) export EACH=1;; esac
 $O/pushapp $2 0 $3 50 > $f.tmp && mv $f.tmp $f.csv; }; export -f one
while read k strengths; do for s in $strengths; do for i in $(seq $F 50 $((F+N-1))); do echo $k $s $i; done; done; done <<'L' | xargs -P4 -L1 bash -c 'one $0 $1 $2'
points 0
points 2 4.5 8 14 24 -1.2 -2 -2.8 -4 -6
points-cost 2 4 6.5 10 16 -1.2 -2 -2.8 -4 -6
tetris .35 .8 1.6 3 5.5 -.17 -.45 -.9 -1.6 -2.8
tetris-cost .35 .8 1.6 3 5.5 -.17 -.45 -.9 -1.6 -2.8
points-each .06 .12 .21 .32 .46 -.06 -.12 -.21 -.32 -.46
tetris-each .06 .12 .21 .32 .46 -.06 -.12 -.21 -.32 -.46
L
