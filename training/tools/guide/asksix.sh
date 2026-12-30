# ask.sh TAG: list and ask all six about TAG/all.bin
T=$1; ./ask-A list $T/all.bin $T/land.bin
while IFS=, read n m p; do echo "$n $m $p"; done < nets.csv | nice -19 xargs -P4 -L1 bash -c './ask-$0 ask $1 $2 '$T'/all.bin '$T'/v-$0.bin'
