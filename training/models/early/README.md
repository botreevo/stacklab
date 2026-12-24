# Early stages of a goals network

Samples for judging how a part-trained player looks, not the start of a real training. [`src/goals.c`](../../src/goals.c) from random weights (seed 20261225), rate .001, no imported boards or weights. The number is the updates done. `EXACT=0 dropplay FIRST GAMES GOAL 0 MODEL` plays them.

| Stage | Going for | Tetrises a game | Tops out | Makes its goal |
|---:|---:|---:|---:|---:|
| 320 | 3 | 1.13 | 91% | 17% |
| 400 | 3 | 2.01 | 73% | 38% |

1,000 games each, 100 pieces, the last a known I, seeds 5,100,000 on. The stages were picked from about 20 by eye, for their strength.
