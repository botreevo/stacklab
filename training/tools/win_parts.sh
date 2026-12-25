#!/bin/bash
# Which parts does playing to win need? Today's network playing to win without a correction and with a formula for its rival's count ("simple"), and
# with both ("whole"), each against its own Tetris-only self on the same deals in the same time a move. PLAN.md, "Does the simple version work on a good network?"
#   OWN=own.bin tools/win_parts.sh OUT DEALS      OWN is made by tools/play_to_win.sh. Resumes, 50 deals a file
#   For another network: NET (row and column; tools/widen.py pads one that reads rows only), PRUNER, TABLE, PRICE. KINDS="whole" for one of the two, FIRST for other deals. The correction and forecast are today's.
set -e; cd "$(dirname "$0")/.."; mkdir -p $1; export O=$(cd $1 && pwd) OWN=$(realpath $OWN) PRUNE=99,.8 LUCK=1 SEARCH_MINE=adaptive PRICE=${PRICE:-.00028} KINDS=${KINDS:-simple whole} n=tetris-only-1-leaffit-then-playouts-1 N=$2 FIRST=${FIRST:-4120024000} py=${PYTHON:-python3}
export NET=$(realpath ${NET:-models/playouts/$n.bin}) PRUNER_NET=$(realpath ${PRUNER:-models/pruner/$n-medium.net}) ADAPT=$(realpath ${TABLE:-models/adaptive/$n-three-ahead.txt}) C=$PWD/models/win/goal-tetris-leaffit-65.bin F=$PWD/models/win/forecast-130-tetris-record.bin; export SEARCH_RIVAL=$NET
[ -x $O/goal ] || make -s BUILD=$O ARCH=native CFLAGS="-DFAST=1 -DSWIFT=2" goal
$py tests/goal.py $O/goal-plain $O/goal $NET $OWN
deals(){ [ -s $1 ] || $py -c "
import sys,numpy as np;sys.path.insert(0,'win');T=np.dtype([('game','<u4'),('rows','<u2',20),('lines','u1'),('rest','u1',3),('points','<i4'),('piece','<u4')])
r=np.zeros(2*$3,T);r['lines']=130;r['game'][::2]=np.arange($2,$2+$3,dtype=np.uint32);r.tofile('$1')"; }
one(){ set -- $1; f=$O/$1/$2-$3; mkdir -p $O/$1; [ -s $f.csv ] || { case $2 in simple) r="0 -";; whole) r="$C $F";; esac; MINE_PRICE=$4 $O/goal match $NET $OWN $r $O/$1.starts $3 $5 > $f.tmp 2> $f.err && mv $f.tmp $f.csv; }; }; export -f one
all(){ xargs -P4 -d'\n' -I{} bash -c 'one "{}"'; }
ratio(){ cat $O/$1/$2-*.err | grep -o 'move [0-9.]*, rival [0-9.]*' | awk '{a+=$2;b+=$4}END{printf "%.4f",a/b}'; } # the comma after the first number doesn't trouble awk
# prices for equal time, from times alone: two guesses, a price between them, and one more step if that's 1.5% out or more
deals $O/time.starts 4121000200 320
if [ ! -s $O/prices ]; then
 for k in $KINDS; do
  for p in .0009 .0025; do deals $O/t$p.starts 4121000200 320; for i in $(seq 0 20 300); do echo "t$p $k $i $p 20"; done; done | all
  a=.0009 b=.0025 ra=$(ratio t.0009 $k) rb=$(ratio t.0025 $k)
  for step in 1 2 3; do
   p=$($py -c "from math import *;a,b,x,y=$a,$b,$ra,$rb;print('%.3g'%(a*exp(-log(x)*log(b/a)/log(y/x))))"); deals $O/t$p.starts 4121000200 320; for i in $(seq 0 20 300); do echo "t$p $k $i $p 20"; done | all; r=$(ratio t$p $k); echo "$k at $p takes $r" | tee -a $O/times.log
   $py -c "import sys;sys.exit(abs($r-1)>=.015)" && break
   if $py -c "import sys;sys.exit($r<1)"; then a=$p ra=$r; else b=$p rb=$r; fi
  done; echo "$k $p" >> $O/prices.tmp
 done; mv $O/prices.tmp $O/prices; fi
deals $O/test.starts $FIRST $N; for i in $(seq 0 50 $((N-1))); do while read k p; do echo "test $k $i $p 50"; done < $O/prices; done | all
$py - $O/test $KINDS <<'P'
import csv,glob,sys,re,numpy as np
d={}
for k in sys.argv[2:]:
    r=sorted((x for f in glob.glob(f'{sys.argv[1]}/{k}-*.csv') for x in csv.DictReader(open(f))),key=lambda x:int(x['start']))
    v=d[k]=np.array([(100*(float(x['win'])-float(x['luck']))-50,100*float(x['win'])-50,float(x['tetrises']),float(x['rival_tetrises']),100*float(x['topped']),100*float(x['rival_topped'])) for x in r]);m=v.mean(0);s=v.std(0)/len(v)**.5
    t=np.array([[float(a) for a in re.search(r'move ([\d.]+), rival ([\d.]+)',open(f).read()).groups()] for f in glob.glob(f'{sys.argv[1]}/{k}-*.err')]).mean(0)
    print(f'{k}: {len(v)} deals, luck out {m[0]:+.2f} ± {s[0]:.2f}, plain {m[1]:+.2f} ± {s[1]:.2f}, Tetrises {m[2]:.2f} v {m[3]:.2f}, topped out {m[4]:.1f} v {m[5]:.1f}%, ms {t[0]:.3f} v {t[1]:.3f} = {t[0]/t[1]:.3f}')
if len(d)==2:e=d['whole']-d['simple'];print('whole less simple: luck out %+.2f ± %.2f, plain %+.2f ± %.2f'%(e[:,0].mean(),e[:,0].std()/len(e)**.5,e[:,1].mean(),e[:,1].std()/len(e)**.5))
P
