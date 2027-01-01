#!/bin/bash
# riskread.sh OUT PAIRS WITHOUT WITH WEIGHT     two networks' folders, without and with the lesson on risk. Leaves OUT/share/risk, the RISK_WEIGHT to use from there on (tools/riskread.py)
set -e; cd "$(dirname "$0")/.."; mkdir -p $1/share
tools/closetrain.sh calls $1 $2 tune without=$(ls $3/avg-70-30000-1000-*.bin) with=$(ls $4/avg-70-30000-1000-*.bin) | tee $1/share/calls.txt
python3 tools/riskread.py $1/tune-said.csv $5 $1/share/risk | tee -a $1/share/calls.txt
