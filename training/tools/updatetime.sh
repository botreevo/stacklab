#!/bin/bash
# What an update costs, for each idea beside ordinary training on the same machine with nothing else running: tools/updatetime.sh OUT MODEL NAME=FLAGS...
# MODEL is a trained network, avg-...-PRICE.bin. Four threads, 600 updates a turn, four turns each, taking turns. The first 200 of a turn aren't counted. Last lines: seconds per 1,000 updates, and the updates that cost as much as 100,000 ordinary ones.
set -e; cd "$(dirname "$0")/.."; mkdir -p $1; O=$(cd $1 && pwd) M=$(realpath $2); shift 2; p=${M##*-}
f="-DROWF=24 -DCOLF=16 -DHID=64 -DSTART=-10 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DLONG_CYCLE=1 -DTHREADS=4 -DEXPECT=1 -fopenmp"
for x in ordinary= "$@"; do n=${x%%=*}; [ -x $O/$n/selfprice ] || make -s ARCH=native CAP=1 WIDTH=16 SPATIAL=1 DELTA=2 CFLAGS="$f ${x#*=}" BUILD=$O/$n $O/$n/selfprice; done
for t in 1 2 3 4; do for x in ordinary= "$@"; do n=${x%%=*}; d=$O/$n-$t; [ -e $d/done ] || { rm -rf $d; mkdir $d; (cd $d; AVERAGES=1000,3000 LOSS=mean ADAPT=1 AIM=.4 BANK=16 BANK_FROM=own BANK_SAFE=-9 BANK_BOARDS=none $O/$n/selfprice run 16$t 600 0 1000 ${p%.bin} both:$M > out); touch $d/done; }; done; done
python3 - $O ordinary $(for x; do echo ${x%%=*}; done) <<'P' | tee $O/times.txt
import csv,sys
O,*names=sys.argv[1:];base=None
for n in names:
    t=[]
    for k in '1234':
        r=list(csv.DictReader(open(f'{O}/{n}-{k}/log-16{k}.csv')));t.append((float(r[-1]['seconds'])-float(r[1]['seconds']))/.4)
    m=sum(t)/4;base=base or m;print(f'{n}: {m:.1f} s per 1,000 updates (turns '+' '.join(f'{x:.1f}' for x in t)+f'), {100000*base/m:,.0f} updates')
P
