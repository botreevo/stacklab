# The app's chance of a perfect ten: today's network and the new one, averaged

**Today's network (`ten-ending-2`) and `ten-ending-4` are both asked about a board, each the way round it knows, and their claims are averaged in the logarithm.** It passed every mark set beforehand against today's network asked the same way. `ten-ending-4` alone missed one, narrowly.

## The test

A is `ten-ending-4`, B is today's network, C is the average. All three are asked by the lower edge column, with the cap. The same boards and deals for all. [The marks](../../PLAN.md), fixed before any of it was read: not behind B by two errors.

| | A | B | **C** | The app until now |
|---|---:|---:|---:|---:|
| Wrecked boards, truth over B: careless (930) | +0.4 ± 1.4 | 0 | **+2.8 ± 0.9** | −59 ± 36 |
| All wrecked boards (3,930) | +2.1 ± 0.8 | 0 | **+1.2 ± 0.4** | −98 ± 8 |
| Hunts lost within 45 pieces, luck 0 (20,000) | **5,769** | 5,615 | **5,577** | |
| Luck +12 (3,000) | 12 | 9 | **5** | 10 |
| Luck +20 (1,000) | 0 | 0 | **1** | 0 |
| Played boards, truth over B: strong | 0.00 ± 0.03 | 0 | **+0.04 ± 0.02** | 0.00 |
| Untidy | +0.17 ± 0.07 | 0 | **+0.14 ± 0.04** | +0.01 |

- **Truth** is the likelihood of what happened, in hundredths of a point per ten made. Half the wrecked boards are mirrored, which is what the app until now fails on.
- **A misses at luck 0:** 154 more of the same 20,000 deals lost by piece 45, 2.2 errors. By piece 80 it had lost 229 fewer.
- **C with a lid,** never over √3 times the lower of the two, was tried as well. It's 2.4 errors behind B on all wrecked boards.
- **Wrecked boards** have 3 to 25 pieces, from careless play and from each one's own favourite landings, and are played on 80 times each by A and B.

## The chance shown, against what happened

| Pieces to come | Strong games: happened | C shows | Untidy games: happened | C shows |
|---|---:|---:|---:|---:|
| 81 to 99 | 1.11% | 1.09% | 0.76% | 0.72% |
| 61 to 80 | 1.15% | 1.14% | 0.73% | 0.70% |
| 41 to 60 | 1.51% | 1.50% | 1.16% | 1.11% |
| 31 to 40 | 2.03% | 2.02% | 1.80% | 1.74% |
| 21 to 30 | 2.49% | 2.48% | 2.43% | 2.36% |
| 16 to 20 | 2.96% | 2.91% | 3.00% | 2.93% |
| 12 to 15 | 3.20% | 3.20% | 3.26% | 3.28% |
| 9 to 11 | 3.44% | 3.41% | 3.41% | 3.32% |

36,000 strong games and 60,000 untidy ones. A board's mirror image shows the same, where the app until now shows 0.03 to 0.25%.

## Jumps and hopeless boards

**How often the claim falls to under a fifth in one step,** in 7,200 hunts at +12, a third of them led by C, a third by B and a third by the app until now:

| | The app until now | A | B | C |
|---|---:|---:|---:|---:|
| Plain play | 0.50% | 0.01% | 0.01% | 0.01% |
| The player changes sides | 4.17% | 0.18% | 0.22% | 0.20% |
| Careless, one landing in ten | 1.18% | 0.51% | 0.66% | 0.56% |

**Hopeless boards called likely:** landings where it says 1% or more and an unrelated network, both ways round, says a tenth of that or less. That network can be the wrong one, so each was played on 800 times. In the table: how many made at most a tenth of what was said, of how many so picked out.

| | Landings looked at | The app until now | A | B | C |
|---|---:|---:|---:|---:|---:|
| Strong games | 1.30 million | 14 of 15 | 9 of 22 | 3 of 4 | **2 of 2** |
| Untidy | 3.17 million | 37 of 41 | 28 of 75 | 10 of 14 | **3 of 7** |
| Began at luck +20 | 1.03 million | 24 of 26 | 24 of 67 | 12 of 14 | **4 of 6** |
| All | 5.50 million | 75 of 82 | 61 of 164 | 25 of 32 | **9 of 15** |

The two networks are seldom wrong about the same board, so the average brings the worst claims down. Most of what A was alone in calling likely really was. [Every one of them](../../results/tens/app-new/wild.csv).

## What it costs, and what stays weak

- **A second network,** 104 KB, and twice the network time. With level edges both networks are asked both ways, four times the time.
- **Boards worth little can still show too much.** Its curves are fitted on boards that came up in play. A network trained on careless games is on its way.
- **Luck has its own strengths,** in [`strengths.csv`](strengths.csv), with the first piece's odds at each level. (Those in [`../ten-ending-4`](../ten-ending-4/strengths.csv) are for A.) On fresh hunts, 1,000 or more a level, the push is within 1.0% of what's set at every level from +1 to +20 and 0.5 to 2.2% under from -1 to -10. Today's app, with the same strong player, is 14% over at +1, 8% at +3, 3% at +5 and 1 to 2% from +7.
- **Perfect tens made, C beside today's app,** the same 4,000 hunts each: 27.2 and 28.8% at +5 (-1.6 ± 0.6), 51.7 and 53.0% at +7 (-1.4 ± 0.7), 93.6 and 93.2% at +12 (+0.4 ± 0.5). Today's app pushes 3.7% and 2.1% harder at +5 and +7, which by the slope between levels is worth about 2 points at each: C isn't behind for the same push. [Every level](../../results/luck/strengths/ten-both/levels.csv).

## What changes in the code

1. **Two networks of the same shape:** `../ten-value-16.weights` (today's, sha256 `28e4353e…`) and `../ten-ending-4/ten-value-16.weights` (`6f6495e6…`). Both take the pieces to come on the clock's old scale of 340 and give ln(chance) + 10, held to −8 to 10.
2. **Which way round,** wherever the networks are asked: take the heights of the leftmost and the rightmost column on the board after the landing, full rows gone, 0 for an empty one. Left higher: the board as it lies. Left lower: its mirror image. Level: both, and the larger claim. Each network by itself.
3. **The cap, on every claim asked:** with 12 or more to come, a claim x 12.25 over it counts as e^-18. No falling back on the other way round. Nothing in 255,000 lucky deals reached it by this rule, so it's only a guard.
4. **The average:** the square root of the two networks' claims multiplied.
5. **The curves** of `curves.json`, `far` and `near`, where today's are. One Tetris to make with 9 or 10 to come goes without a curve, and 8 or fewer are counted exactly, as before.

| Pieces to come | 12 | 17 | 25 | 38 | 55 | 75 | 100 |
|---|---|---|---|---|---|---|---|
| Cap, claim x 12.25 | .15 | .09 | .055 | .035 | .0235 | .0155 | .0085 |

Between those the cap's logarithm runs on a straight line.

## The files

| File | |
|---|---|
| `ten-luck.js` | the reference code: `makeTenLuck(today's weights, pruner, ten-ending-4's weights)` |
| `curves.json` | the two curves, on the same grid as today's |
| `boards.json` | 137 boards to check against, half of them mirror images |
| `check.js` | `node check.js` holds `ten-luck.js` to those |

**In `boards.json`:** `board` has 20 rows from the top, the leftmost cell worth 512. `raw` and `raw_mirrored` are today's network's own output, `raw2` and `raw2_mirrored` the other's. `claim` is the averaged chance, not yet x 12.25. `shown` is the chance to show. `chances` is for I O J L S Z T, what luck goes by. `shown_before` is what the app showed until now. The empty board shows 1.102% (1.079% before).

The same claims by [`src/tenrival.c`](../../src/tenrival.c), written apart from this, are within 0.2%.
