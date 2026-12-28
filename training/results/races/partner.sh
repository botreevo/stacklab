#!/bin/bash
# what should a top-out cost beside a weaker partner, where it ends the game? -> t10/
cd /home/user/races; while [ ! -e t9/done ]; do sleep 3; done; mkdir -p t10; cp ar-partner t10/ar; export LOOK=3 BOTH=1 SAFE=1 MARKS=1 PARTNER=.4
for f in 0 500; do for x in 75 150 300 644 2000 6000; do echo "FLAT=$x t10/ar play /home/user/push/training/models/tetris-rc-longer-dial-1.bin 100 $((10200000+f)) 500 > t10/$x-$f.csv"; done; done | xargs -P4 -d '\n' -I{} bash -c '{}'; touch t10/done
