# One goals network with 0 to 64 units switched on (sample)

From a 27-minute trial of [`src/units.c`](../../src/units.c), started from step 1's network with its heaviest units first. N.bin is the network with the first N hidden units on, and N/64 of the row features, column features and filters, rounded up. Each is a plain goals network with the other weights 0: `EXACT=0 dropplay FIRST GAMES 5 0 N.bin`. The design is in [PLAN.md](../../PLAN.md), "One network, many strengths", and first strengths of all four trials are in [results/units-sample.csv](../../results/units-sample.csv).
