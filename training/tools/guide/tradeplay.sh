cd "${WORK:?folder with the ask-* programs and boards}"; T=tt; python3 tradeplay.py $T make
declare -A K=([A-30]=3.45 [A-50]=.062 [D-30]=2.5 [D-50]=.056 [E-30]=2.9 [E-50]=.033 [B-30]=3.1 [B-50]=.062 [C-30]=2.95 [C-50]=.056)
line(){ m=$(grep ^$1 nets.csv|cut -d, -f2);p=$(grep ^$1 nets.csv|cut -d, -f3); echo "$1 $m $(python3 -c "print($p*${K[$1-$2]})") $2 ${3:-0}"; } # no blank at the end, or xargs -L joins the lines
for k in A D E; do for r in 30 50; do line $k $r; done; done | nice -5 xargs -P4 -L1 bash -c './ask-$0 roll $1 $2 '$T'/roll.bin '$T'/roll-$0-$3.bin 128 100 0 3'
python3 tradeplay.py $T ends
for k in A D E; do for r in 30 50; do for j in B C; do line $j $r $k; done; done; done | nice -5 xargs -P4 -L1 bash -c './ask-$0 value $1 $2 '$T'/end-$4-$3.bin '$T'/endv-$4-$3-$0.bin'
python3 tradeplay.py $T read
