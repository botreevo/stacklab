#!/bin/bash
# fresh.sh PICK.bin : the fresh tests of the picked race network, each read once. -> t5/
cd /home/user/races; export LOOK=3 BOTH=1 SAFE=1; M=/home/user/push/training/models/race/longer-2; D=/home/user/push/training/models/tetris-rc-longer-dial-1.bin; P=$1; mkdir -p t5; cp $P t5/pick.bin; P=t5/pick.bin
cp anyrace t5/anyrace; A=t5/anyrace
[ -s mess91.txt ] || ./totens mess $M.bin:$M.rule 91 60000 - > mess91.txt
head -20000 mess91.txt > t5/m10.txt
tail -n +30001 mess91.txt | head -2000 | awk '{print 11+(NR-1)%90,$2}' > t5/m11.txt
tail -n +40001 mess91.txt | head -1000 | awk '{print 30,$2}' > t5/m30.txt
tail -n +50001 mess91.txt | head -1000 | awk '{print 100,$2}' > t5/m100.txt
pick(){ env DUMP=t5/pick-$1.dump ${5:+FROM=$5} $A play $P $2 $3 $4 > t5/pick-$1.csv; }
two(){ # the dial until ten are left, then today's race network, on fresh pieces from 20,000,000 up
 env STOP=10 HAND=t5/two-$1.hand ${5:+FROM=$5} $A play $D $2 $3 $4 > t5/two-$1-a.csv; n=$(wc -l < t5/two-$1.hand)
 EXTRA=150 FROM=t5/two-$1.hand ./totens play $M.bin:$M.rule 10 $(( (20000000/n+1)*n )) $n > t5/two-$1-b.csv; }
rule(){ env OLD=1 ${5:+FROM=$5} ./races play $M.bin:$M.rule $2 $3 $4 > t5/rule-$1.csv; }
dial(){ env ${5:+FROM=$5} $A play $D $2 $3 $4 > t5/dial-$1.csv; }
export A P M D; export -f pick two dial rule
T=10000000
cat > t5/jobs <<J
pick 100 100 $T 2000
two 100 100 $T 2000
dial 100 100 $T 2000
rule 100 100 $T 2000
pick 10 10 $T 20000
EXTRA=150 ./totens play $M.bin:$M.rule 10 $T 20000 > t5/today-10.csv
pick m11 100 0 2000 t5/m11.txt
two m11 100 0 2000 t5/m11.txt
dial m11 100 0 2000 t5/m11.txt
rule m11 100 0 2000 t5/m11.txt
pick 30 30 $T 4000
two 30 30 $T 4000
dial 30 30 $T 4000
rule 30 30 $T 4000
pick m10 10 0 20000 t5/m10.txt
FROM=t5/m10.txt EXTRA=150 ./totens play $M.bin:$M.rule 10 0 20000 > t5/today-m10.csv
pick m100 100 0 1000 t5/m100.txt
two m100 100 0 1000 t5/m100.txt
dial m100 100 0 1000 t5/m100.txt
rule m100 100 0 1000 t5/m100.txt
pick m30 30 0 1000 t5/m30.txt
two m30 30 0 1000 t5/m30.txt
dial m30 30 0 1000 t5/m30.txt
rule m30 30 0 1000 t5/m30.txt
J
xargs -P4 -d '\n' -I{} bash -c '{}' < t5/jobs 2> t5/errors; touch t5/done
