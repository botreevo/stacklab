# The app's chance of a perfect ten: ten-ending-4 and ten-careless-1, averaged

**Complete: networks, curves and luck's strengths go in together.** The strengths of `../ten-both` don't fit these networks.

## Whose chance it is

The chance that **`deep90`**, our best player, makes a perfect ten from here. It makes 1.338 ± 0.008% from an empty board (40,000 games not used for the fit, the luck of the deals taken out). `../ten-both` showed the chances of a weaker player that makes about 1.1%.

**The empty board shows 1.363%** (1.102% before). That's 1.8% of itself too high, a little over three errors. After the first piece it's right: 1.339% shown, 1.338% happened.

| Pieces to come | Happened, strong games | Shows | `../ten-both` shows |
|---|---:|---:|---:|
| 81 to 100 | 1.339 ± 0.008% | 1.331% | 1.081% |
| 61 to 80 | 1.408 ± 0.008% | 1.411% | 1.160% |
| 41 to 60 | 1.862 ± 0.010% | 1.861% | 1.582% |
| 31 to 40 | 2.444 ± 0.012% | 2.460% | 2.132% |
| 21 to 30 | 2.959 ± 0.014% | 2.955% | 2.641% |
| 16 to 20 | 3.457 ± 0.015% | 3.451% | 3.168% |
| 12 to 15 | 3.784 ± 0.015% | 3.793% | 3.555% |
| 9 to 11 | 4.640 ± 0.016% | 4.626% | 4.387% |
| **Overhang boards** | **0.875 ± 0.011%** | **0.888%** | **0.045%** |

40,000 strong games, 2.7 million boards. On untidy boards (8,800 games), lucky ones (5,000) and wrecked ones (10,000) every range is within 3% or two errors. [All of it](../../results/tens/app-new/shown/shown.csv).

- **When the player differs, so does the chance.** In 4,000 games led by `ten-careless-1` with a smaller search, 5% fewer tens happened than are shown. That player is weaker: its search alone costs 4%.
- **Boards that are all but lost** show about 0.0005% where 0.00002% happened. Both are nothing on the screen.
- **Sudden drops** to under a fifth in one step: 0.01% of steps in plain play, 0.18 ± 0.01% when the player changes sides (0.23 before), 0.51 ± 0.02% in careless play (0.53).

**To fit them to another player:** `tools/tenrefit.sh`. It makes the games it needs and takes about 6 core-hours; its `says` line names the networks, and must be changed to these two.

## What changes against `../ten-both`

One network file: `ten-ending-2` goes, `ten-careless-1` comes. The way round, the average, the count from 8 to come and the 16-bit format are the same.

| Network | File | sha256 |
|---|---|---|
| `ten-ending-4` | [`../ten-ending-4/ten-value-16.weights`](../ten-ending-4/ten-value-16.weights) | `6f6495e67e87e21756d814d076ebf6a7f1bb6d39b8dbe2831312c5ecd219e989` |
| `ten-careless-1` | [`ten-careless-1-16.weights`](ten-careless-1-16.weights) | `9b77f3a5bec0150fbcbf9d783adc16e89b42303d244e78d1eaa36d4d82100f4b` |

Both take the pieces to come on the clock's old scale of 340. Made by `tools/tenconvert.py IN OUT refit` and `tools/pack16.py`; the first network's file comes out the same byte for byte that way.

## Why these two

`ten-ending-2` is blind to overhangs: boards where the outer two columns are open together and the second is roofed over higher up. The strong player builds them on purpose, in a third of its games.

| | Tens with no search, 40,000 deals | Chance given up by its favourite landing | On overhangs | Mistakes missed | False alarms |
|---|---:|---:|---:|---:|---:|
| **These two** | **0.784 ± 0.005%** | **0.89%** | 1.2% | 6.1% | 8.8% |
| `ten-ending-4` alone | 0.763% | 0.92% | 1.2% | 6.3% | 9.4% |
| `ten-careless-1` alone | 0.761% | 1.00% | 1.3% | 6.6% | 8.6% |
| `../ten-both` | 0.741% | 1.77% | 4.4% | 8.9% | 11.4% |
| `ten-ending-2` alone | 0.700% | 7.4% | 25% | 20% | 16% |

Chance given up: 3,951 boards, a quarter each from strong play, overhangs, untidy play and wrecks, judged by a search four pieces deep that ends in another network's values. A mistake is a landing under 75% of the best.

## What to change in the code

1. **The second network's file.** `makeTenLuck(ten-ending-4's bytes, pruner, ten-careless-1's bytes)`. The claims are averaged, so their order doesn't matter.
2. **`far` and `near`** of `curves.json`, on the same grid as before. Only the rows from 9 to come are new. Those for 3 to 8, which nothing uses, are the old ones.
3. **The cap stays.** On 3.6 million boards the averaged claim never came over 0.73 of it.
4. **Luck's strengths:** [`strengths.csv`](strengths.csv), with the first piece's odds at each level, in place of `../ten-both`'s. Luck goes by the claims without the curves, so these curves don't change it. On fresh hunts, 1,000 or more a level, the push is within 1.7% of what's set at every level from +1 to +20, and 0.7 to 2.5% under from -1 to -10. -11 to -20 are from the fit alone, as before. Above +7 they're within 1.5% of the present pair's; below 0 they're 11 to 19% stronger. [Every level](../../results/luck/strengths/ten-deep90/levels.csv).

`node check.js` holds `ten-luck.js` to `boards.json`: 161 boards, 24 of them overhangs from held-out games. The fields are [`../ten-both`](../ten-both/README.md)'s, but `raw` is `ten-ending-4`'s own output, `raw2` `ten-careless-1`'s, and `shown_before` what `../ten-both` shows.

[`held-out-boards.csv`](../../results/tens/app-new/held-out-boards.csv) has 20,000 boards from games not used for the fit, 4,000 a kind, with what came of each. `made` less 1.25 x `luck` has the same mean as `made` and far less noise.
