#!/bin/bash
# Judges a one-stage network at a 60% Tetris rate as the larger dial was (PLAN.md, "The one-stage recipe held at a 60% Tetris rate"). Run from training/. Finished steps are kept.
# usage: tools/steady60-judge.sh NETWORK OUTDIR
#   1 the Tetris rate at each price of a life   2 the level above which to search, by time alone   3 Tetrises a life with that search, and without
set -e
net=$(realpath "$1"); mkdir -p "$2"; out=$(realpath "$2"); shape="-DROWF=36 -DCOLF=24 -DHID=96 -DSTART=-10 -DFAST=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1"
mk="make -s ARCH=native CAP=1 WIDTH=24 SPATIAL=1 DELTA=2"; b=$out/build; export WIDTH=24 SPATIAL=1 DELTA=2 FLAGS="$shape" BUILD=$out/searched
$mk CFLAGS="$shape -DLONG_CYCLE=1" BUILD=$b $b/both; $mk CFLAGS="$shape -DLONG_CYCLE=1" BUILD=$BUILD $BUILD/doomboth
[ -f $out/rates.done ] || { LOW=${LOW:-30} HIGH=${HIGH:-60000} STEP=2 WORKERS=4 PIECES=500000 SEED=71 timeout 5000 python3 tools/dialrates.py table $b/both "$net" $out/rates.csv; touch $out/rates.done; }
price=$(python3 tools/dialrates.py price $out/rates.csv 60); echo "price for 60%: $(python3 -c "print($price/1200)") Tetrises"
# one core, the rest idle: 200,000 pieces on streams 5 and 6, no search and best 3 above each level, in turn
[ -f $out/level ] || python3 - $BUILD/doomboth "$net" $price $out <<'P'
import csv, os, subprocess, sys, time
exe, net, price, out = sys.argv[1:]; rows = []
for stream in (5, 6):
    for level in (None, -4, -5, -6, -7, -8, -9):
        e = {**os.environ, 'PRICE': price}; e.pop('BUILD', 0)
        if level is not None: e.update(SEARCHED='1', SEARCH='3', SEARCH_ABOVE=str(level))
        t = time.process_time(); c = os.times().children_user
        try: subprocess.run([exe, 'rate', net, str(stream), '200000'], env=e, check=True, capture_output=True, timeout=400); us = (os.times().children_user-c)*5
        except subprocess.TimeoutExpired: us = float('nan')
        rows.append(dict(level='none' if level is None else level, stream=stream, us_a_piece=round(us, 1))); print(rows[-1], flush=True)
none = sum(r['us_a_piece'] for r in rows if r['level'] == 'none')
ratio = {l: sum(r['us_a_piece'] for r in rows if r['level'] == l)/none for l in (-4, -5, -6, -7, -8, -9)}; print(ratio)
with open(out+'/times.csv', 'w', newline='') as f: w = csv.DictWriter(f, rows[0], lineterminator='\n'); w.writeheader(); w.writerows(rows)
open(out+'/level', 'w').write(str(min((l for l in ratio if ratio[l] == ratio[l]), key=lambda l: abs(ratio[l]-1.06))))
P
level=$(cat $out/level); echo "best 3 above $level"
[ -s $out/lives-search.csv ] || SEARCH=3 SEARCH_ABOVE=$level SEED=47 PIECES=4000000 timeout 6000 python3 tools/searchedlives.py $out/lives-search.csv steady60=$net:$price & x=$!
[ -s $out/lives-none.csv ] || { sleep 20; SEED=47 PIECES=4000000 timeout 6000 python3 tools/searchedlives.py $out/lives-none.csv steady60=$net:$price; } & y=$!
wait $x; wait $y; cat $out/lives-*.csv
