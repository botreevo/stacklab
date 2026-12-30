# strong.sh WORK TAG SEED BOARDS_EACH : boards from the six networks' own play and nobody's slips, then everyone's opinions
cd "$1"; shift; T=$1; mkdir -p $T
while IFS=, read n m p; do echo "$n $m $p"; done < nets.csv | nice -19 xargs -P4 -L1 bash -c './ask-$0 play $1 $2 '$2' $((100*'$3')) 0 100 '$T'/p-$0.bin'
cat $T/p-?.bin > $T/all.bin
./ask-A list $T/all.bin $T/land.bin
while IFS=, read n m p; do echo "$n $m $p"; done < nets.csv | nice -19 xargs -P4 -L1 bash -c './ask-$0 ask $1 $2 '$T'/all.bin '$T'/v-$0.bin'
