# The app's chance of a perfect ten: the mended pair

**Not in the app yet. The coordinator has passed it on for the next update.** Networks, curves and luck's strengths are all here, and the three go in together: the strengths of `../ten-deep90` were found for other networks.

Two networks taught from boards played on to the end. They take the place of `ten-ending-4` and `ten-careless-1`, one each. [The test](../../RESULTS.md#with-late-boards-held-in-place-the-mended-pair-passes-every-mark-truer-chances-and-about-9-more-perfect-tens-without-search).

## What to change in the code, against `../ten-deep90`

1. **Both network files.** `makeTenLuck(ten-mended-ending's bytes, pruner, ten-mended-careless's bytes)`. Their order doesn't matter.

   | File | Taught from | Bytes | sha256 |
   |---|---|---:|---|
   | [`ten-mended-ending-16.weights`](ten-mended-ending-16.weights) | `ten-columns-1` | 104,044 | `576d48c0d551e921b6db1ab20e51951550b9378dbd5bec2382c832d5228c2504` |
   | [`ten-mended-careless-16.weights`](ten-mended-careless-16.weights) | Turbo2's careless network, seed 912 | 104,044 | `2cd1b9303e3765309e86ec7bba16afd0482ad5cec587aba95f9198ddf02c0333` |

2. **`far` and `near`** of [`curves.json`](curves.json), on the same grid as before.
3. **Luck's strengths:** [`strengths.csv`](strengths.csv), with the first piece's odds at each level, 0 to +20. On fresh hunts the push is within 1.5% of what's set at every level ([every level](../../results/luck/strengths/ten-mended/levels.csv)). They're 6% over today's at +1, 5% at +5, 3% at +10 and 2% at +20. Luck goes by the claims without the curves. **At high levels it makes fewer tens than today's pair for the same push:** 3 points at +10, 2 at +12, half a point at +20, none at +5 and +7 ([measured](../../RESULTS.md#luck-in-hunts-by-the-mended-pair-the-push-is-right-but-at-10-it-makes-3-points-fewer-tens-than-the-present-pair)). **There are none below 0:** they weren't asked for, and `../ten-deep90`'s don't fit these networks.

4. **If the solver deals luck,** its table is [today's](../../results/luck/budget/small/up.txt), unchanged: [a refit for this pair did no better](../../RESULTS.md#the-hunters-new-pair-needs-no-new-luck-table). What changes is the first piece's odds.
   - [`solver-first.csv`](solver-first.csv): levels 0 to +20, the odds of I, O, J, L, S, Z and T from the empty board with 100 to come, the budget, and what's left of it after that piece. The budget is in whole millionths, rounded down, and the cost rounded up.
   - [`solver-examples.csv`](solver-examples.csv): 12 boards of this pair's at +1, +5, +10 and +20, each with the seven chances, the budget left, the x's, odds and cost. `rows` is the board as in `boards.json`. A chance here is 0 only where no landing keeps the ten, with no rule of its own for holes. The solver works on 12.25 x the chance, at most 1.
   - Both by [`tools/solverfirst.py`](../../tools/solverfirst.py), from the 16-bit files here. If the networks are packed smaller, make the list from the packed ones and hold it to this: done for today's pair, a packed list was within 0.0001 in every odds and 0.00002 in what's left.

**What stays:** the shape of the networks, the clock's scale of 340, which way round to ask, the average, and [the cap](../ten-both/README.md#what-changes-in-the-code). On 517,000 strong and lucky boards neither network's claims came over 0.79 of the cap. Claims are already divided by 1.65, so nothing more is to be done to them.

**The exact count at the end is untouched:** with 8 or fewer to come, or one Tetris to make with 9 or 10, the app counts as it does now and the curves aren't used. From 9 to 20 it averages one piece ahead, and that average uses the networks down to 8 to come as before.

**Size:** the same two files of 104,044 bytes. Squeezed by gzip they're 165,333 bytes, today's 166,279, so the download doesn't grow.

## Checking it

`node check.js` holds [`ten-luck.js`](ten-luck.js) to [`boards.json`](boards.json): the same 161 boards as `../ten-deep90`, with the new answers. The fields are [`../ten-both`](../ten-both/README.md#the-files)'s, but `raw` is `ten-mended-ending`'s own output, `raw2` `ten-mended-careless`'s, and `shown_before` what `../ten-deep90` shows. The claims by [`src/tenrival.c`](../../src/tenrival.c), from the networks before rounding to 16 bits, are within 1%.

[`luck-boards.json`](luck-boards.json) has the same boards with the seven odds luck should give them at +1, +5, +10 and +20, worked out from their `chances` by [`tools/luckboards.py`](../../tools/luckboards.py). All have 9 or more to come, so the third from last isn't among them.

The files come from [`models/shared/teachers`](../../models/shared/teachers) by `app/export.py value` and `tools/pack16.py`. Today's two come out the same that way, byte for byte.

## What a player would see

30,000 games by the best player, `ten-candidate-1`, not used for the curves:

| Pieces to come | Happened | Shows | `../ten-deep90` shows |
|---|---:|---:|---:|
| 81 to 100 | 1.350 ± 0.014% | 1.360% | 1.330% |
| 61 to 80 | 1.408 ± 0.014% | 1.428% | 1.398% |
| 41 to 60 | 1.838 ± 0.018% | 1.856% | 1.823% |
| 31 to 40 | 2.426 ± 0.024% | 2.441% | 2.427% |
| 21 to 30 | 2.913 ± 0.025% | 2.934% | 2.900% |
| 16 to 20 | 3.369 ± 0.029% | 3.397% | 3.369% |
| 12 to 15 | 3.632 ± 0.029% | 3.666% | 3.634% |
| 9 to 11 | 4.414 ± 0.033% | 4.444% | 4.370% |

± is 95%.

- **The empty board shows 1.407%,** where today's shows 1.363% and the best player makes about 1.357%. That's 3.7% of itself too high. After three pieces it's 1 to 2% too high, and by ten under 1%. The overall level is about 1% high because the games the curves were fitted on went a little better than others.
- **What's better** is telling boards apart: hopeless ones, ones that close the last open outer column, and which of the likely ones are likelier.
