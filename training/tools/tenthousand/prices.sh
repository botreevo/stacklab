#!/bin/bash
# The price at which each seed's player takes the record player's time a move, within 0.02, by 48 races of block 60 each, taking turns.
set -e; cd "$(dirname "$0")"; export RATES=../../results/grown-dial/rate-table-leg-2.csv
for s in ${SEEDS:-20261224 20261225}; do [ -f price-$s ] || python3 setprice.py $s; done | tee -a prices.log
