#!/bin/bash
# The price on dying for a network trained at -5 luck, then its lives (PLAN.md, "An endless player trained for −5 luck"). usage, from training/, after tools/minuslives.sh build OUT:   tools/minussearch.sh OUT NAME NET POINTS
# POINTS is training's last price. 20 lives (5150000 to 5150019) at 1, 3 and 10 times it, outwards by 3 while an end wins, then the first 8 lives of the table at the winner; run tools/minuslives.sh for the other 24. Finished lives are kept
set -e; O=$(cd $1; pwd) N=$2; export PLAYER=$(realpath $3)
P=$(python3 -c "p=float('$4');print(*['%.2f'%(p*m) for m in (1,3,10)])")
while :; do
 # every life of every price in one queue of four, so that a long life leaves no core idle; then the cells' csv files
 for i in $(seq 5150000 5150019); do for p in $P; do echo $p $i; done; done | xargs -P4 -L1 bash -c 'CORES=1 PLAYER_PRICE=$0 tools/minuslives.sh play '$O' '$N'-$0 $1 1 2>/dev/null' || true
 for p in $P; do PLAYER_PRICE=$p tools/minuslives.sh play $O $N-$p 5150000 20; done
 r=$(python3 - $O $N $P <<'Y'
import sys,csv
o,n,*P=sys.argv[1:];P=sorted(P,key=float);s=[]
for p in P:
    r=list(csv.DictReader(open(f'{o}/{n}-{p}.csv')));assert len(r)==20
    t=sum(int(x['tetrises']) for x in r);d=sum(int(x['topped_out']) for x in r);k=sum(int(x['pieces']) for x in r)
    s.append(t/max(d,1));print(f'price {p} ({float(p)/1200:.0f} Tetrises): {t/max(d,1):.0f} Tetrises a death, {d} deaths, {k/20:.0f} pieces a life',file=sys.stderr)
i=s.index(max(s))
if i==0: print('more','%.2f'%(float(P[0])/3),*P)
elif i==len(P)-1: print('more',*P,'%.2f'%(float(P[-1])*3))
else: print('best',P[i])
Y
)
 echo "$r $(date -u +%T)"; set -- $r; [ $1 = best ] && break; shift; P="$*"
done
PLAYER_PRICE=$2 tools/minuslives.sh play $O $N-first 5160000 8; cat $O/$N-first.csv; echo "DONE $(date -u +%T)"
