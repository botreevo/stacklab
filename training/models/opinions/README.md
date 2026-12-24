# Opinions to mix into a good network (samples)

Each is the second 32 units of a goals network, for `python3 tools/opinions.py mix models/units/32.bin OPINION.npz OUTDIR WEIGHT...`. The strengths by weight are in [results/opinions-sample.csv](../../results/opinions-sample.csv): going for 5, 1,000 games each, seeds 5,100,000 on.

- **Trained by play, stopped early:** early25, early50 and early90 are 32-unit goals networks from random weights, stopped after the updates below.
- **Made up:** flat (even tops, low, holes ignored), clear (fewest cells left, low) and both are fitted to hand-written rules.

| File | Updates |
|---|---:|
| early25 | 36 |
| early50 | 79 |
| early90 | 204 |

early90.bin is the same network as a plain goals network, for `src/strengths.c`.

They were trained with `ONLYUNITS=32 units - DIR 20261226 SECONDS`, the rate falling over that time.
