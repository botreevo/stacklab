#!/bin/bash
# The 10,000-piece record player over fresh blocks, four at a time, so a challenger can be paired with it later. PLAN.md, "The record player's half of a 10,000-piece confirmation"
# usage: tools/recordrows.sh OUTDIR FIRST [LAST]     blocks FIRST to LAST (or FIRST+3), 256 races each, joined in results/grown-dial/record-FIRST-LAST.csv. Prints no score. Carries on where it stopped
# First: tools/deeprace.sh OUTDIR build. It makes the programs and replays three stored races, two of which end early.
set -e; cd "$(dirname "$0")/.."; out=$(realpath "$1"); last=${3:-$(($2+3))}; mkdir -p "$out/rows"; export out PRUNER_NET=models/pruner/larger-high-dial-3.net RATES=results/grown-dial/rate-table-leg-2.csv PRUNE=99,.97
[ -x "$out/race" ] && [ -x "$out/dialluck" ]
one(){ f=$out/rows/$1-$2; [ -s $f.luck ] && return; RACES=$2-$(($2+7)) TIMES=$f.moves timeout 1800 "$out/race" $1 $1 models/tetris-s24-36-24-96-high-dial-3.bin > $f.tmp 2> $f.err && mv $f.tmp $f.csv && timeout 600 "$out/dialluck" $f.moves models/tetris-rc-high-dial-1.bin results/dial/rate-table-high-1.csv > $f.ltmp 2>> $f.err && mv $f.ltmp $f.luck && rm $f.moves || echo "FAILED $1 $2"; }; export -f one
for r in $(seq 0 8 248); do for b in $(seq $2 $last); do echo $b $r; done; done | xargs -P 4 -L 1 bash -c 'one $0 $1'
python3 - "$out" $2 $last <<'P'
import csv,sys
# topped: ended before 10,000 pieces, as in every stored file. race.c's own flag is also set if the last piece fills the board, which costs nothing
out,first,last=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]);rows=[]
for b in range(first,last+1):
 for s in range(0,256,8):
  C=list(csv.DictReader(open(f'{out}/rows/{b}-{s}.csv')));L=list(csv.DictReader(open(f'{out}/rows/{b}-{s}.luck')));assert len(C)==len(L)==8
  for i,(c,j) in enumerate(zip(C,L)):
   assert (int(c['block']),int(c['race']))==(b,s+i)==(int(j['block']),int(j['race'])) and all(c[k]==j[k] for k in ('points','tetrises')) and int(j['topped'])==(int(c['pieces'])<10000) and (c['topped']=='1' or c['pieces']=='10000')
   rows.append(['record',b,s+i,*(c[k] for k in ('points','tetrises','nes','pieces')),*(j[k] for k in ('topped','luck','made','lost')),c['lines'],'','',''])
assert len(rows)==256*(last+1-first);o=f'results/grown-dial/record-{first}-{last}.csv';f=open(o,'w',newline='');w=csv.writer(f,lineterminator='\n');w.writerow('player,block,race,points,tetrises,nes,pieces,topped,luck,made,lost,lines,close,changed,seconds'.split(','));w.writerows(rows);f.close();print(len(rows),'races in',o)
P
