# askrates.sh WORK TAG STEP : every network's word on every STEPth board of TAG, at its prices for 30, 40 and 50%
cd "$1"; T=$2; mkdir -p $T-rates; python3 -c "
import numpy as np;from lib import A;np.fromfile('$T/all.bin',A)[::$3].tofile('$T-rates/all.bin')"
./ask-A list $T-rates/all.bin $T-rates/land.bin
while read n k r; do IFS=, read _ m p < <(grep ^$n nets.csv); echo $n $m $(python3 -c "print($p*$k)") $T-rates $r; done <<N | nice -10 xargs -P4 -L1 bash -c './ask-$0 ask $1 $2 $3/all.bin $3/v-$0-$4.bin'
D 2.5 30
D .056 50
F 2.68 30
E 2.9 30
E .033 50
A 3.45 30
A .062 50
B 3.1 30
B .062 50
C 2.95 30
C .056 50
A 1 40
B 1 40
C 1 40
D 1 40
E 1 40
F 1 40
N
