#!/bin/bash
# From a network that plays for Tetrises to one that plays to win at 130 lines, with nothing borrowed, and its tests. PLAN.md, "From random weights to a player that plays to win".
#   NET=network.bin PRUNER=pruner.net TABLE=table.txt PRICE=.00012 tools/simple_win.sh make OUT [UPDATES]      OUT/win.bin and OUT/win-price.txt. 0 updates: no correction
#   ... tools/simple_win.sh edge OUT FIRST_DEAL DEALS         against its own Tetris-only self in the same time, luck out
#   ... OPPONENT='command' tools/simple_win.sh duel OUT FIRST_DEAL DEALS   against another player, a `goal serve`
# NET reads the board by rows only, as tools/simple.sh makes it. Needs AVX-512 to be this quick. Everything resumes.
set -e; what=$1; mkdir -p "$2"; export O=$(cd "$2" && pwd) NET=$(realpath $NET) PRUNER_NET=$(realpath $PRUNER) ADAPT=$(realpath $TABLE) PRICE=${PRICE:-.00012} PRUNE=99,.8 py=${PYTHON:-python3}; a=$3 b=$4; cd "$(dirname "$0")/.."
[ -x $O/total-search ] || make -s BUILD=$O ARCH=native CFLAGS="-DFAST=1 -DSWIFT=1 -mprefer-vector-width=512 -DCOLF=0 -DRESIDUAL=0 -DRATE=.0005f" goal $O/total-search
deals(){ # FILE FIRST COUNT: empty boards, both sides on the pieces of one seed
 [ -s $1 ] || $py -c "
import sys,numpy as np;sys.path.insert(0,'win');T=np.dtype([('game','<u4'),('rows','<u2',20),('lines','u1'),('rest','u1',3),('points','<i4'),('piece','<u4')])
r=np.zeros(2*$3,T);r['lines']=130;r['game'][::2]=np.arange($2,$2+$3,dtype=np.uint32);r.tofile('$1')"; }
rule(){ [ -s $O/win.bin ] && echo $O/win.bin || echo 0; }
play(){ # DIR DEALS_FILE COUNT EACH MINE_PRICE
 mkdir -p $1; export D=$1 F=$2 EACH=$4 MINE_PRICE=$5 RULE=$(rule) SEARCH_MINE=adaptive LUCK=1
 if [ -n "$OPPONENT" ]; then export RIVAL_COMMAND=$OPPONENT; else export SEARCH_RIVAL=$NET; fi
 seq 0 $4 $(($3-1)) | xargs -P4 -I{} bash -c 'f=$D/{}; [ -s $f.csv ] || { $O/goal match $NET $O/own.bin $RULE - $F {} $EACH > $f.tmp 2> $f.err && mv $f.tmp $f.csv; }'; }
case $what in
make)
 # 1. its own games without search: how far its forecasts miss, and where practice begins
 [ -s $O/own.bin ] || { for i in 0 1 2 3; do PRICE=1e9 $O/total-search $((3998000000+i*2500)) 2500 12 .5 $NET > $O/own$i & done; wait; cat $O/own? > $O/own.tmp; rm $O/own?; mv $O/own.tmp $O/own.bin; }
 # 2. the correction, by self-play
 n=${a:-9000}; [ $n = 0 ] || [ -s $O/win.bin ] || (cd $O; ./goal train $NET own.bin 1 $n; mv goal-1.bin win.bin)
 # 3. the price at which it takes as long a move as playing for Tetrises. Only times are read
 deals $O/time.starts 4121000000 160
 for p in 4 8 14; do play $O/time-$p $O/time.starts 160 20 $($py -c "print($PRICE*$p)"); done
 $py - $O $PRICE > $O/win-price.txt <<'P'
import glob,math,re,sys
v=[]
for x in (4,8,14):
    t=[re.search(r'move ([\d.]+), rival ([\d.]+)',open(f).read()).groups() for f in glob.glob(f'{sys.argv[1]}/time-{x}/*.err')]
    v.append((math.log(x),math.log(sum(float(a) for a,_ in t)/sum(float(b) for _,b in t))));print('price x',x,'time x %.3f'%math.exp(v[-1][1]),file=sys.stderr)
(a,b),(c,d)=v[:2] if v[1][1]<=0 else v[1:]
print('%.3g'%(float(sys.argv[2])*math.exp(a-b*(c-a)/(d-b))))
P
 echo "price to aim to win: $(cat $O/win-price.txt)";;
edge|duel)
 d=$O/$what-$a; mkdir -p $d; deals $d.starts $a $b; play $d $d.starts $b 50 ${MINE:-$(cat $O/win-price.txt)}
 $py - $d <<'P'
import csv,glob,re,sys,numpy as np
v=np.array([(100*float(r['win']),100*(float(r['win'])-float(r['luck'])),int(r['tetrises']),int(r['rival_tetrises']),100*int(r['topped']),100*int(r['rival_topped'])) for f in glob.glob(sys.argv[1]+'/*.csv') for r in csv.DictReader(open(f))]);m=v.mean(0);s=v.std(0)/len(v)**.5
t=np.array([[float(x) for x in re.search(r'move ([\d.]+), rival ([\d.]+)',open(f).read()).groups()] for f in glob.glob(sys.argv[1]+'/*.err')]).mean(0)
print(f'{len(v)} games: win share over 50, luck out {m[1]-50:+.2f} ± {s[1]:.2f}, plain {m[0]-50:+.2f} ± {s[0]:.2f}; Tetrises {m[2]:.2f} v {m[3]:.2f}; topped out {m[4]:.1f}% v {m[5]:.1f}%; ms a move {t[0]:.2f} v {t[1]:.2f}')
P
 ;; esac
