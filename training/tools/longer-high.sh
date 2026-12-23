#!/bin/bash
# Do the larger high-rate dials gain from longer training? (PLAN.md, "Longer training for the larger high-rate dials".) Run from training/. Finished steps are kept.
# usage: tools/longer-high.sh WORK train LEG | look LEG | read LEG        LEG 1: 11,700 updates more. LEG 2: 23,400 more, from leg 1's end
#   train   both seeds, two threads each, with WORK/trainer: src/selfprice.c of commit f330c17 built for two threads, as seed 1 and 2 were
#   look    rate table, 20M pieces at 60%, and replays at 54% and 60% with replay seeds 1 and 2; also the replays of the two starting networks
#   read    the gain over the starting network at the same Tetris rate
set -e
mkdir -p "$1"; W=$(realpath "$1"); leg=$3; export M=$PWD/models W leg; start=$M/tetris-s24-36-24-96-high-dial
dial="-DSTART=-10 -DFAST=1 -DSWIFT=${SWIFT:-0} -mprefer-vector-width=512 -DREBORN=1 -DDISCOUNT=.997 -DDIAL=64 -DDIAL_LOW=3600. -DDIAL_HIGH=72000000. -DTETRIS_ONLY=1"
export shape="-DROWF=36 -DCOLF=24 -DHID=96 $dial"
case $2 in
train) u=$((11700*leg)); for s in 1 2; do d=$W/leg$leg-s$s; mkdir -p $d; from=$start-$s.bin; [ $leg = 1 ] || from=$W/leg1-s$s/final-$s-240000.bin
  [ -f $d/final-$s-240000.bin ] || (cd $d; LOSS=mean ADAPT=0 OMP_NUM_THREADS=2 OMP_WAIT_POLICY=passive $W/trainer run $s $u $((u/4)) 1000 240000 both:$from >> out 2>&1) & done
 for p in $(jobs -p); do wait $p; done; sha1sum $W/leg$leg-s?/final-?-240000.bin;;
look) for s in 1 2; do n=$W/leg$leg-s$s; ln -sf final-$s-240000.bin $n/net.bin; tools/larger-high-test.sh $n/net.bin $s $n/test build; tools/larger-high-test.sh $n/net.bin $s $n/test table
   mkdir -p $W/start-s$s/test; ln -sf $start-$s.bin $W/start-s$s/net.bin; cp results/dial/rate-table-larger-high-$s.csv $W/start-s$s/test/rates.csv; done
 one(){ set -e; read who s what seed <<< "$1"; d=$W/$who-s$s; f=$d/test/$what${seed:+-$seed}.csv; [ -s $f ] && return; echo "$(date -u +%T) $1"
  if [ $what = direct ]; then tools/larger-high-test.sh $d/net.bin $s $d/test lives60; cp $d/test/lives60.csv $f
  else SEED=$seed WIDTH=24 SPATIAL=1 DELTA=2 WORKERS=1 PIECES=2000000 FLAGS="$shape" timeout 3000 python3 tools/raredeaths.py $f.tmp $who-$s-$what=both:$d/net.bin:$(python3 tools/dialrates.py price $d/test/rates.csv $what); mv $f.tmp $f; fi; }; export -f one
 { for s in 1 2; do echo "leg$leg $s direct"; done; for r in 1 2; do for w in 54 60; do for s in 1 2; do echo "leg$leg $s $w $r"; echo "start $s $w $r"; done; done; done; } | xargs -P4 -d '\n' -I{} bash -c 'one "{}"';;
read) python3 - "$W" "$leg" <<'P'
import csv, math, sys
W, leg = sys.argv[1], int(sys.argv[2])
def lives(who, s):
    p = {}
    for w in (54, 60):
        r = [next(csv.DictReader(open(f'{W}/{who}-s{s}/test/{w}-{k}.csv'))) for k in (1, 2)]
        p[w] = (sum(float(x['tetrises_per_piece'])*1000 for x in r)/2, sum(math.log(float(x['tetrises_per_life'])) for x in r)/2, math.hypot(*(float(x['rel_se']) for x in r))/2)
    b = (p[60][1]-p[54][1])/(p[60][0]-p[54][0])  # log life a point of Tetris rate, this network's own: moves each life to exactly 54 or 60
    return {w: (p[w][0], p[w][1], p[w][1]+b*(w-p[w][0]), p[w][2]) for w in p}
for s in (1, 2):
    a = lives('start', s); print(f'seed {s}')
    for who in ['start']+[f'leg{k}' for k in range(1, leg+1)]:
        x = lives(who, s); g = []
        for w in (54, 60):
            rate, raw, at, se = x[w]; d = at-a[w][2]; e = math.hypot(se, a[w][3]); g.append((d, e))
            print(f'  {who:6} {math.exp(raw):9,.0f} Tetrises a life at {rate:.2f}%; at exactly {w}%: {math.exp(at):9,.0f} +/- {100*se:.0f}%' + (f', {math.exp(d):.2f} times the start (95% {math.exp(d-1.96*e):.2f}-{math.exp(d+1.96*e):.2f})' if who != 'start' else ''))
        if who != 'start':
            d = sum(q[0] for q in g)/2; e = math.hypot(*(q[1] for q in g))/2; print(f'  {who:6} both rates: {math.exp(d):.2f} times (log {d:+.3f} +/- {e:.3f}) {"GAIN" if d > 2*e else "no gain shown"}')
P
;;
*) sed -n 2,7p "$0"; exit 2;;
esac
