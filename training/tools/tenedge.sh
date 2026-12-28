#!/bin/bash
# measure.sh: exact chances of every landing at a sample of the bank's positions, n by n, taken by claim. Rerun to go on
# E: a folder with env.sh (the player's environment) and bank/, the positions that EDGE=e-FIRST saved in lots of 250 games
. $E/env.sh; cd $E/bank
[ -s all ] || cat $(ls e-* | sort) > all
go(){ n=$1 want=$2 most=$3 bits=$4
 share=$(../../tv/bin/python - $n $want <<'P'
import sys,numpy as np
n,w=int(sys.argv[1]),float(sys.argv[2])
import os
a=np.fromfile('all',np.uint8);z=int(os.environ['Z']);a=a.reshape(-1,z);h=a[:,:24].copy().view('<i4').reshape(-1,6);c=a[:,16:20].copy().view('<f4').ravel()[h[:,1]==n].astype(float)
lo,hi=1e-12,1.
for _ in range(80):
    m=(lo*hi)**.5
    if np.minimum(1,c/m).sum()>w:lo=m
    else:hi=m
print(hi);print(n,len(c),'positions, sum of claims',c.sum(),file=sys.stderr)
P
); for i in 0 1 2 3; do [ -e x$n-$i.csv ] || { ../edge exact all $n $share $most $bits $i,4 $M > x$n-$i.t && mv x$n-$i.t x$n-$i.csv; } & done; wait; cat x$n-?.csv > x$n.csv; echo "$n $(wc -l < x$n.csv) $(date -u +%T)"; }
export Z=124; go 8 400 3000000 22; go 9 1200 3000000 22; go 10 600 6000000 23; go 11 320 40000000 26; go 12 100 40000000 26
