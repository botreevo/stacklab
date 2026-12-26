# collect.sh WORK TAG SEED BOARDS_EACH : boards from all six networks at four carelessness levels, then everyone's opinions
cd "$1"; shift; T=$1; mkdir -p $T
while IFS=, read n m p; do for s in 0 .03 .1 -.3; do echo "$n $m $p $s"; done; done < nets.csv | nice -19 xargs -P4 -L1 bash -c './ask-$0 play $1 $2 $((20+'$2')) $((100*'$3')) $3 100 '$T'/p-$0-$3.bin'
: > $T/all.bin; for n in A B C D E F; do for s in 0 .03 .1 -.3; do cat $T/p-$n-$s.bin; done; done > $T/all.bin
./ask-A list $T/all.bin $T/land.bin
while IFS=, read n m p; do echo "$n $m $p"; done < nets.csv | nice -19 xargs -P4 -L1 bash -c './ask-$0 ask $1 $2 '$T'/all.bin '$T'/v-$0.bin'
