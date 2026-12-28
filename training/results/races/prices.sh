#!/bin/bash
# what should a top-out cost where it ends the game? the untrained dial told one price throughout. -> t9/, then the every-rate races
cd /home/user/races; mkdir -p t9; export LOOK=3 BOTH=1 SAFE=1 MARKS=1; cp ar-small t9/ar; S="t9/ar play /home/user/push/training/models/tetris-rc-longer-dial-1.bin 100"
{ for x in 644 2000 6000 0; do for f in 0 1000; do echo "FLAT=$x DUMP=t9/empty-$x-$f.dump $S $((10000000+f)) 1000 > t9/empty-$x-$f.csv"; done; done; for x in 644 2000 6000 0; do echo "FLAT=$x DUMP=t9/careless-$x-0.dump FROM=t5/m100.txt $S 0 1000 > t9/careless-$x-0.csv"; done; } | xargs -P4 -d '\n' -I{} bash -c '{}'; touch t9/done
unset MARKS; rm -rf t8; bash every.sh
