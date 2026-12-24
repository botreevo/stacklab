# Early stages of a goals network

Samples for judging how a part-trained player looks, not the start of a real training. [`src/goals.c`](../../src/goals.c) from random weights (seed 20261225), rate .001, no imported boards or weights. The number is the updates done. `EXACT=0 dropplay FIRST GAMES GOAL 0 MODEL` plays them.

| Stage | Going for | Tetrises a game | Tops out | Makes its goal |
|---:|---:|---:|---:|---:|
| 320 | 3 | 1.13 | 91% | 17% |
| 400 | 3 | 2.01 | 73% | 38% |

1,000 games each, 100 pieces, the last a known I, seeds 5,100,000 on. The stages were picked from about 20 by eye, for their strength.

**These bury the opening too:** about 33 covered holes after 20 pieces at both stages, and no more by piece 50 (400 games each, going for 3).

`points-2000.bin` and `points-8000.bin` are another run at 2,000 and 8,000 updates (seed 2423003283): width 32, bands of five rows, playing for points in 100-piece games. They are weak players in [the pictures of weak play](../../RESULTS.md#which-kind-of-weak-play-looks-right). [`tools/looks.sh`](../../tools/looks.sh) builds and plays them.

`totals-238-SEED-50.bin` are 238-weight networks (the shape in [models/small](../small/README.md)) stopped after 50 updates, about a second of training from random weights. Hardly players by themselves (0.00 to 0.34 Tetrises in 100 pieces), but [a good opinion to weaken a strong player with](../../RESULTS.md#a-learned-opinion). Made by `gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=0 -DWIDTH=14 -DCAP=340 -DDELTA=0 -DCOLUMNS=3 -DBUMPS=0 src/pool.c -lm -o train` and `TRAIN_RATE=.0015 ./train SEED 800`, which saves the network at 50 on the way.
