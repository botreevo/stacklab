#!/bin/bash
# Games without search by averages of networks (PLAN.md, "Averaging several networks' values for perfect tens"):   tools/tenaverage.sh WORK FIRST PARTS [CORES]
# WORK holds nets/, the players and libraries as src/guests.h says, and mixes.txt: a line each, NAME PLAYER GUESTS|- MODEL... . 25,000 games a part in WORK/g/NAME-FIRST.csv; finished ones are kept: run it again to go on.
set -e; cd "$(dirname "$0")/.."; export W=$(realpath $1) TEN_TABLE=${TEN_TABLE:-$(realpath $1)/table10.bin}; mkdir -p $W/g
one(){ read -r name player guests models <<< "$2"; o=$W/g/$name-$1; [ -s $o.csv ] || { cd $W; [ $guests = - ] || export GUESTS=$guests; ./$player $1 25000 0 $models > $o.part 2>/dev/null && mv $o.part $o.csv || { echo "FAILED $*" >&2; exit 255; }; }; }; export -f one
for ((i=0;i<$3;i++)); do while read -r l; do [ -z "$l" ] || printf '%s\0%s\0' $(($2+i*25000)) "$l"; done < $W/mixes.txt; done | xargs -0 -P${4:-4} -n2 bash -c 'one "$0" "$1"'
echo "all there"
