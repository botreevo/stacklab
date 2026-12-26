# A new perfect-ten network for the app: `ten-ending-4`, asked both ways round

The files here are final. **The test on fresh games is running, and its numbers will go in this note** ([its plan](../../PLAN.md)).

| File | |
|---|---|
| `ten-value-16.weights` | the network, 104,044 bytes, the size of today's. sha256 `6f6495e67e87e21756d814d076ebf6a7f1bb6d39b8dbe2831312c5ecd219e989` |
| `curves.json` | `far` and `near`, on the same grid as today's: 15 numbers of pieces to come by 11 of ln(claim x 12.25) |
| `ten-luck.js` | the reference code: `../ten-luck.js` with those curves, both ways round and the cap |
| `boards.json` | 133 boards to check against: the empty one, 60 from strong, untidy and lucky games, the freak game, and all their mirror images |
| `check.js` | `node check.js` holds `ten-luck.js` to those |

## What changes in the code

1. **The network's inputs, shape and output are as before.** It takes the pieces to come x 64 on the clock's old scale of 340: its own scale of 100 is already worked into the weights. The output is ln(chance) + 10, held to -8 to 10, for an even deal to the end, so x 12.25 with the last three pieces as the game deals them.
2. **The cap, on each way by itself.** With 12 or more to come, if the claim x 12.25 is over the cap, the claim is e^-18, the least there is. The page then shows <0.01%, not 0%, without a special case. Below 12 to come there's no cap.
3. **The larger of the two ways,** the board and its mirror image, wherever the network is asked: the chance, the average a piece ahead (for each landing), luck and warnings.
4. **The curves** `far` and `near` where today's are. One Tetris to make with 9 or 10 to come still goes without a curve, and 8 or fewer are still counted exactly.
5. **Luck's strengths and the odds of the first piece,** levels -20 to 20, are in [`strengths.csv`](strengths.csv); their errors are in [`hunts.csv`](../../results/luck/strengths/ten-ending-4/hunts.csv). The first piece's odds are from the 32-bit file. They were found with both ways and without the cap, and hold with it: put the cap on each way in luck too, as `said` does. On 1,000 fresh hunts each at +2, +5, +10 and +20 it moves the push by 0.1 to 0.2%, and touches 0.6% of the deals with 12 or more to come.

| Pieces to come | 12 | 17 | 25 | 38 | 55 | 75 | 100 |
|---|---|---|---|---|---|---|---|
| Cap, claim x 12.25 | .15 | .09 | .055 | .035 | .0235 | .0155 | .0085 |
| Highest true claim near there | .10 | .06 | .035 to .048 | .022 to .030 | .017 | .0106 | .005 |

Between those numbers the cap's logarithm runs on a straight line. The highest true claims come from 3 million boards of real games and 4,000 games that began at luck +20, and three networks agree on them to about 10%. **What it can't catch:** wild claims below it, mostly of 1 to 3% with fewer than about 40 to come.

**In `boards.json`:** `board` has 20 rows from the top, the leftmost cell worth 512. `raw` and `raw_mirrored` are the network's own output. `claim` is the larger chance after the cap, not yet x 12.25. `shown` is the chance to show. `chances` is for I O J L S Z T, what luck goes by. `shown_before` is what today's network and curves show. All are by the 16-bit file, which moves claims by 0.14% of themselves, and at most by 0.4% where they're over 0.1%.

**The empty board** shows 1.117% (1.079% today). Its raw output is 2.2024.

**A board and its mirror image** get the same number, but for a few close to the end: a slide or turn under a roof can work on one side only.
