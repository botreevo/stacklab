# the tradeoff's playouts again with 30% of moves by the simple player, who makes topping out common enough to count
cd /tmp/claude-0/s/257144191635/scratchpad/guide; mkdir -p tc; cp tt/t-all.bin tt/t-land.bin tt/t-pairs.npy tc/; sed "s/T=tt; /T=tc; /;s/ 128 100 0 3'/ 128 100 -.3 3'/" tradeplay.sh | tail -n +1 > tradeplay-c.sh; bash tradeplay-c.sh
