#!/bin/bash
# The price at which each seed's player takes the 1,000-piece record player's time a move, within 0.02, by races of block 60 taking turns.
set -e; cd "$(dirname "$0")"; export LATER_WORTH=44
for s in 20261224 20261225; do [ -f price-$s ] || python3 setprice.py $s; done | tee -a prices.log
