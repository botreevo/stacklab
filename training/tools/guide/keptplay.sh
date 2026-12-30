sed "s/RULES=([^)]*)/RULES=('kept',)/" strongplay.py > keptplay.py; python3 keptplay.py th make
P(){ while IFS=, read n m p; do case $1 in *$n*) echo $n $m $p $2;; esac; done < nets.csv; }
P AEF | nice -19 xargs -P3 -L1 bash -c './ask-$0 roll $1 $2 th/roll.bin th/roll-$0-0.bin 128 100 0 1'
python3 keptplay.py th ends
for k in A E F; do P BCD $k; done | nice -19 xargs -P4 -L1 bash -c './ask-$0 value $1 $2 th/end-$3-0.bin th/endv-$3-0-$0.bin'
python3 keptplay.py th read > th/play.txt; echo KEPTPLAYED
