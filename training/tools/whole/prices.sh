#!/bin/bash
# The price at which each player takes the record network's time a move, within 0.02. Nothing else may be running.
set -e; cd "$(dirname "$0")"; M=../../models; TP=$M/pruner/tetris-only-1-24000-avg3000-medium.net TT=$M/adaptive/tetris-only-1-24000-avg3000-three-ahead.txt
{ python3 setprice.py finished ./rrace run/table.txt run/pruner.net run/network.bin .00012
  python3 setprice.py borrowed ./rrace $TT $TP run/network.bin .00012
  python3 setprice.py before ./rrace run/table.txt run/pruner.net run/state/model-105600.bin .00012; } | tee prices.log
