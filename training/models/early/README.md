# Early stages of a goals network

Samples for judging how a part-trained player looks, not the start of a real training. [`src/goals.c`](../../src/goals.c) from random weights (seed 20261225), rate .001, no imported boards or weights. The number is the updates done. `EXACT=0 dropplay FIRST GAMES GOAL 0 MODEL` plays them.

| Stage | Going for | Tetrises a game | Tops out | Makes its goal |
|---:|---:|---:|---:|---:|
| 320 | 3 | 1.13 | 91% | 17% |
| 400 | 3 | 2.01 | 73% | 38% |

1,000 games each, 100 pieces, the last a known I, seeds 5,100,000 on. The stages were picked from about 20 by eye, for their strength.

**These bury the opening too:** about 33 covered holes after 20 pieces at both stages, and no more by piece 50 (400 games each, going for 3).

`points-2000.bin` and `points-8000.bin` are another run at 2,000 and 8,000 updates (seed 2423003283): width 32, bands of five rows, playing for points in 100-piece games. They are weak players in [the pictures of weak play](../../RESULTS.md#which-kind-of-weak-play-looks-right). [`tools/looks.sh`](../../tools/looks.sh) builds and plays them.
