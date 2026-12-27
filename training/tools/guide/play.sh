# play.sh WORK TAG : playouts from both boards of 400 test pairs a rule
cd "$1"; shift; T=$1; python3 play.py $T make
for s in 0 -.3; do for k in A E F; do m=$(grep ^$k nets.csv|cut -d, -f2);p=$(grep ^$k nets.csv|cut -d, -f3); echo "$k $m $p $s"; done; done | nice -19 xargs -P4 -L1 bash -c './ask-$0 roll $1 $2 '$T'/roll.bin '$T'/roll-$0-$3.bin 128 100 $3 1'
python3 play.py $T ends
for s in 0 -.3; do for k in A E F; do for j in B C D; do m=$(grep ^$j nets.csv|cut -d, -f2);p=$(grep ^$j nets.csv|cut -d, -f3); echo "$j $m $p $k-$s"; done; done; done | nice -19 xargs -P4 -L1 bash -c './ask-$0 value $1 $2 '$T'/end-$3.bin '$T'/endv-$3-$0.bin'
python3 play.py $T read
