#!/bin/bash
# The 10,000-piece record player, looking three ahead when a rival is close, raced over 10,000 pieces. Run from training/. Steps carry on where they stopped.
# usage: tools/deeprace.sh OUTDIR STEP      (4 cores with AVX-512)
#   build    programs, then a check: with the look off, a stored race of the record player has to repeat (a minute)
#   time     both players in turns on one core, nothing else running: seconds a race and ms a move (6 minutes)
#   races    1,024 races of 10,000 pieces, blocks 600-603 or BLOCKS, and their luck (80 minutes or so)
#   record   the same races by the record player itself, for new blocks: BLOCKS="948 949 950 951", one folder for each 1,024. Then PLAYER=record and join
#   join     all of them in OUTDIR/races.csv. Prints no result
# Settings: MARGIN (40), a rival's gap in points; TOP (3), landings that can be rivals; DEEP (.97), share of replies kept three ahead; KEEP (.97), the share everywhere else; FIRST (0: off), landings further behind than this by the network alone aren't searched
# The version at the record's own time: MARGIN=13 FIRST=250
set -e
mkdir -p "$1"; out=$(realpath "$1"); export out MARGIN=${MARGIN:-40} TOP=${TOP:-3} DEEP=${DEEP:-.97} KEEP=${KEEP:-.97} FIRST=${FIRST:-0}
net=models/tetris-s24-36-24-96-high-dial-3.bin; judge=models/tetris-rc-high-dial-1.bin
dial="-DREBORN=1 -DDISCOUNT=.997 -DDIAL=64 -DDIAL_LOW=3600. -DDIAL_HIGH=72000000."; shape="-DWIDTH=24 -DROWF=36 -DCOLF=24 -DHID=96"
cc="gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DCAP=1 -DSPATIAL=1 -DDELTA=2 -DSTART=-10 -DLONG_CYCLE=1 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1"
race="$shape $dial -DDIALRACE=1 -DPRUNER=1 -DRACE_H=10000 -DPLAY_H=10000 -DSEARCH=3 -DREPLIES=1"
export PRUNER_NET=models/pruner/larger-high-dial-3.net RATES=results/grown-dial/rate-table-leg-2.csv net judge
record(){ PRUNE=99,.97 timeout 900 "$out/$2" $1 $1 $net; }
new(){ PRUNE=99,$KEEP LOOK=0,1,0,0 WITHIN=1e9 timeout 900 "$out/lookrace" $1 $1 $net; }
luck(){ timeout 300 "$out/dialluck" $1 $judge results/dial/rate-table-high-1.csv; }
export -f new record luck
case $2 in
build) $cc -DWIDTH=16 $dial src/dialluck.c -o "$out/dialluck" -lm -ldl
 $cc $race src/race.c -o "$out/race" -lm -ldl; $cc $race -DMEMO=18 src/lookrace.c -o "$out/lookrace" -lm -ldl
 for p in race lookrace; do RACES=0-0 TIMES=$out/check.moves record 600 $p > "$out/check.csv" 2> /dev/null; luck "$out/check.moves" > "$out/check.luck"; rm "$out/check.moves"
 grep -q "^600,0,835200,696,0,7.2678,5.0119,2.2558$" "$out/check.luck" && echo "$p: the stored race repeats exactly" || { echo "$p: NOT the stored race:"; cat "$out/check.luck"; exit 1; }; done
 # and two in which the record player dies: a safe race shows nothing of how a death is valued
 for x in 602,118,590,8911 603,186,408,5999; do IFS=, read b r tetrises pieces <<< $x; for p in race lookrace; do RACES=$r-$r record $b $p 2> /dev/null | awk -F, -v t=$tetrises -v n=$pieces 'NR==1{for(i=1;i<=NF;i++)c[$i]=i}NR>1&&$c["tetrises"]==t&&$c["pieces"]==n{ok=1}END{exit !ok}' && echo "$p: dies in race $b/$r as stored" || { echo "$p: NOT the stored race $b/$r"; exit 1; }; done; done;;
time) for i in 0 1 2 3 4 5; do for p in record new; do s=$(date +%s%N); RACES=$i-$i TIMES=$out/time.moves $p 60 race 2> /dev/null | awk -F, -v p=$p -v s=$s 'NR==1{for(i=1;i<=NF;i++)c[$i]=i}NR>1{n=$c["pieces"]}END{"date +%s%N"|getline e;printf "%s %d %.2f\n",p,n,(e-s)/1e9}'; done; done | tee "$out/time.txt" | awk '{n[$1]+=$2;t[$1]+=$3}END{for(p in n)printf "%s: %.2f s for 10,000 pieces, %.3f ms a move\n",p,t[p]/n[p]*10000,t[p]/n[p]*1000}'; rm -f "$out/time.moves";;
races|record) export WHO=$2; mkdir -p "$out/races"
 one(){ f=$out/races/$1-$2; [ -s $f.luck ] && return; RACES=$2-$(($2+7)) TIMES=$f.moves $([ $WHO = record ] && echo record || echo new) $1 race > $f.tmp 2> $f.err && mv $f.tmp $f.csv && luck $f.moves > $f.ltmp 2>> $f.err && mv $f.ltmp $f.luck && rm $f.moves; }; export -f one
 for r in $(seq 0 8 248); do for b in ${BLOCKS:-600 601 602 603}; do echo $b $r; done; done | xargs -P ${WORKERS:-4} -L 1 bash -c 'one $0 $1'
 ls "$out"/races/*.luck | wc -l;;
join) python3 - "$out" ${PLAYER:-deeper$MARGIN} <<'P'
import csv,glob,sys
out,player=sys.argv[1:];N={}
for f in glob.glob(out+'/races/*.luck'):
 C={(r['block'],r['race']):r for r in csv.DictReader(open(f[:-5]+'.csv'))}
 for j in csv.DictReader(open(f)):
  c=C[j['block'],j['race']];assert c['tetrises']==j['tetrises']
  N[int(j['block']),int(j['race'])]=[player,j['block'],j['race'],c['points'],c['tetrises'],c['nes'],c['pieces'],int(int(c['pieces'])<10000),j['luck'],j['made'],j['lost'],c['lines'],c.get('close',''),c.get('changed',''),c.get('seconds','')]
assert len(N)==1024,len(N)
w=csv.writer(open(out+'/races.csv','w'),lineterminator='\n');w.writerow('player,block,race,points,tetrises,nes,pieces,topped,luck,made,lost,lines,close,changed,seconds'.split(','));w.writerows(N[k] for k in sorted(N));print('1024 races in',out+'/races.csv')
P
;;
*) sed -n 2,11p "$0"; exit 2;;
esac
