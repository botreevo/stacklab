#!/bin/bash
# can the endless network for every rate play races, told only the price of a top-out? beside the best high-rate network of its size. -> t8/
cd /home/user/races; while [ ! -e t10/done ]; do sleep 3; done; mkdir -p t8; export LOOK=3 BOTH=1 SAFE=1; M=/home/user/push/training/models; L=$M/tetris-s24-36-24-96
E="./ar-every play $L-every-rate-low-half.bin" H="./ar-high play $L-high-dial-3.bin" S="./ar-small play $M/tetris-rc-longer-dial-1.bin"
run(){ xargs -P4 -d '\n' -I{} bash -c '{}'; }
for x in 1 2; do echo "SCALE=$x $E 100 9300000 400 > t8/try-every-$x.csv"; echo "SCALE=$x $H 100 9300000 400 > t8/try-high-$x.csv"; done | run
best(){ python3 - t8/try-$1-1.csv t8/try-$1-2.csv <<'P'
import sys; sys.path.insert(0, '/home/user/push/training/tools')
import anyrace as a
v = [a.score(a.load(f))[1][1][0] for f in sys.argv[1:]]; print(1 + (v[1] < v[0]))
P
}
e=$(best every) h=$(best high); echo "every $e high $h" > t8/scale
{ for n in 100:0:500 100:500:500 30:0:1500 10:0:4000; do IFS=: read k f g <<< $n; echo "SCALE=$e $E $k $((10000000+f)) $g > t8/every-$k-$f.csv"; echo "SCALE=$h $H $k $((10000000+f)) $g > t8/high-$k-$f.csv"; done; echo "$S 10 10000000 4000 > t8/small-10-0.csv"; } | run; touch t8/done
