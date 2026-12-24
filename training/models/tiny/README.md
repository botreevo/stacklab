# Fewer weights than one unit (samples)

One unit of each kind is 109 weights. Here only some are on, always in the same order, and each file was trained for itself for 100 s (about 1,100 updates) by [`src/tiny.c`](../../src/tiny.c), starting from [models/units/1.bin](../units/). `EXACT=0 dropplay FIRST GAMES GOAL 0 FILE` plays them. 300 games each, going for 5, seeds 5,100,000 on:

| File | Weights on | Tetrises | Tops out |
|---|---:|---:|---:|
| weights-92 | 92 | 1.22 | 52% |
| weights-94 | 94 | 1.64 | 45% |
| weights-96 | 96 | 3.46 | 20% |
| cells-3 | 100, the pattern sees 3 cells | 0.01 | 100% |
| cells-4 | 101, the pattern sees 4 cells | 3.58 | 30% |

All steps are in [results/tiny-sample.csv](../../results/tiny-sample.csv).
