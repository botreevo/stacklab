# A new perfect-ten network for the app: `ten-ending-4`

**Not used alone.** In the last test it lost more games early than today's network asked the same way, by 2.2 errors, and [the average of both](../ten-both/README.md) goes in instead. This network's weights are still half of it.

**Which way round it's asked changed at 14:10 UTC, 26 December.** The larger claim of the two ways picked blunders early in a game, for a player without search (found on the app's side). Now the lower edge column decides, and both are asked only if the edges are level. The tables below were made with the larger of both, and are the same with the new rule to 0.01 or 0.02 points.

**On mirrored boards today's network shows almost nothing where the chance is as good as ever; the new one is right both ways round. On boards as they come the two are about equally true.** With the larger of both ways it cost twice the network time; by the lower edge it's the same as today's unless the edges are level.

## The chance shown, against what happened

Fresh games nobody had read: 36,000 by a strong player and 80,000 that began untidily. Every board is asked about as it is and as its mirror image. The error of "happened" is 0.01 to 0.06.

| Strong games, pieces to come | Happened | Today shows | Today, mirrored | New shows, either way |
|---|---:|---:|---:|---:|
| 81 to 99 | 1.11% | 1.10% | **0.20%** | 1.10% |
| 61 to 80 | 1.15% | 1.14% | **0.05%** | 1.14% |
| 41 to 60 | 1.51% | 1.51% | **0.05%** | 1.50% |
| 31 to 40 | 2.03% | 2.04% | **0.05%** | 2.03% |
| 21 to 30 | 2.49% | 2.50% | **0.05%** | 2.47% |
| 16 to 20 | 2.96% | 2.94% | **0.11%** | 2.91% |
| 12 to 15 | 3.20% | 3.21% | **0.08%** | 3.19% |
| 9 to 11 | 3.44% | 3.34% | **0.24%** | 3.39% |

| Untidy games, pieces to come | Happened | Today shows | Today, mirrored | New shows, either way |
|---|---:|---:|---:|---:|
| 81 to 99 | 0.75% | 0.75% | **0.05%** | 0.74% |
| 61 to 80 | 0.72% | 0.70% | **0.03%** | 0.71% |
| 41 to 60 | 1.15% | 1.12% | **0.03%** | 1.12% |
| 31 to 40 | 1.80% | 1.75% | **0.04%** | 1.75% |
| 21 to 30 | 2.43% | 2.38% | **0.05%** | 2.36% |
| 16 to 20 | 2.98% | 2.94% | **0.12%** | 2.92% |
| 12 to 15 | 3.25% | 3.26% | **0.08%** | 3.25% |
| 9 to 11 | 3.43% | 3.31% | **0.25%** | 3.36% |

It's as close at each size of chance: where the new one shows 1.33%, 1.35% happened; 2.69%, 2.69%; 4.66%, 4.68%; 9.91%, 10.07% (strong games). 12,000 games that began at luck +5, +10 and +20 look the same. All of it: [`shown.csv`](../../results/tens/app-new/shown.csv).

"Mirrored" matters for a player who keeps the empty column on the other side from today's network's own play.

**By the likelihood of what happened, on boards as they come** (above 0: the new one is truer; hundredths of a point per ten made):

| | Over 20 to come | 9 to 20 to come |
|---|---:|---:|
| Strong | −0.10 ± 0.04 | +0.68 ± 0.09 |
| Untidy | +0.05 ± 0.08 | +0.66 ± 0.13 |
| Lucky | −0.07 ± 0.04 | +0.69 ± 0.14 |

These are small. On mirrored boards the new one gains 350 to 430.

## Choosing landings by it

- **Perfect tens,** taking the largest claim without a search, 100,000 deals: 0.570 ± 0.027% for the new one, 0.510 ± 0.026% for today's. The difference, 0.060 ± 0.037, isn't settled.
- **A different best landing** on 15% of choices in strong games, 20% in untidy ones and 13% in games that began at +20.
- **A mistake mark differs** on 4.4%, 6.9% and 3.6% of landings. The new one marks today's best landing on 0.7%, 2.0% and 0.9% of choices.

## Where the new one is worse

- **Twice the time, with the larger of both ways.** In `ten-luck.js` in a browser slowed 4 times, beside other work, median ms, today and new: the chance with over 20 to come 0.8 and 1.5, with 9 to 20 to come 50 and 101, the seven chances behind luck 36 and 73. The exact count of the last 8 is untouched.
- **A shade less true with over 20 to come in strong games,** by 2.5 errors, too little to see on the page.
- **It shows a little low with 16 to 30 to come,** by 0.02 to 0.09 points. Today's mostly does too, by less.
- **Wild claims under the cap** still happen, mostly 1 to 3% with fewer than 40 to come, where the other networks say a tenth of that or less. Over all landings a player could make, it's 1 in 100,000 in strong games, 1 in 46,000 in untidy ones and 1 in 20,000 in games that began at +20. Today's network has 1 in 81,000, 93,000 and 54,000. On 859,000 boards that came up in these games the new one had none. (It counts as wild here at 10 times what today's network says, asked both ways.) Played on since: most of the boards only this network called likely [really were](../ten-both/README.md), and about a third were hopeless.
- **Fewer perfect tens at middling luck:** in Turbo7's fresh hunts, 26.9 against 28.8% at +5 (± 0.7) and 49.5 against 53.0% at +7 (± 0.9). Much of that is that today's strengths push harder than they should. At +20 it's 99.7 against 99.4% (± 0.1). [Every level](../../results/luck/strengths/ten-ending-4/levels.csv).

**What these numbers can't say:** "happened" means for a strong player that chooses by today's network with a search. That's what the app's % means, and it favours today's network if anything. The strong games were to be 100,000; there was time for 36,000.

## The files

The network, curves, code and boards haven't changed since they were first handed over (94e953ec). `strengths.csv`, from Turbo7, is new.

| File | |
|---|---|
| `ten-value-16.weights` | the network, 104,044 bytes, the size of today's. sha256 `6f6495e67e87e21756d814d076ebf6a7f1bb6d39b8dbe2831312c5ecd219e989` |
| `curves.json` | `far` and `near`, on the same grid as today's: 15 numbers of pieces to come by 11 of ln(claim x 12.25) |
| `ten-luck.js` | the reference code: `../ten-luck.js` with those curves, that rule and the cap |
| `boards.json` | 137 boards to check against: the empty one, 60 from strong, untidy and lucky games, the freak game, two that one way round misjudges, and all their mirror images |
| `check.js` | `node check.js` holds `ten-luck.js` to those |

## What changes in the code

1. **The network's inputs, shape and output are as before.** It takes the pieces to come x 64 on the clock's old scale of 340: its own scale of 100 is already worked into the weights. The output is ln(chance) + 10, held to -8 to 10, for an even deal to the end, so x 12.25 with the last three pieces as the game deals them.
2. **The cap, on each way by itself.** With 12 or more to come, if the claim x 12.25 is over the cap, the claim is e^-18, the least there is. The page then shows <0.01%, not 0%, without a special case. Below 12 to come there's no cap.
3. **Which way round to ask,** wherever the network is asked: the chance, the average a piece ahead (for each landing), luck and warnings. Take the heights of the leftmost and the rightmost column on the board after the landing, full rows gone, 0 for an empty one. Left higher: the board as it lies. Left lower: its mirror image. Level: both, and the larger claim. If the only way asked is over the cap, there's no falling back on the other.
4. **The curves** `far` and `near` where today's are. One Tetris to make with 9 or 10 to come still goes without a curve, and 8 or fewer are still counted exactly.
5. **Luck's strengths and the odds of the first piece,** levels -20 to 20, are in [`strengths.csv`](strengths.csv); their errors are in [`hunts.csv`](../../results/luck/strengths/ten-ending-4/hunts.csv). The first piece's odds are from the 32-bit file. They were found with both ways and without the cap, and hold with it: put the cap on each way in luck too, as `said` does. On 1,000 fresh hunts each at +2, +5, +10 and +20 it moves the push by 0.1 to 0.2%, and touches 0.6% of the deals with 12 or more to come.

| Pieces to come | 12 | 17 | 25 | 38 | 55 | 75 | 100 |
|---|---|---|---|---|---|---|---|
| Cap, claim x 12.25 | .15 | .09 | .055 | .035 | .0235 | .0155 | .0085 |
| Highest true claim near there | .10 | .06 | .035 to .048 | .022 to .030 | .017 | .0106 | .005 |

Between those numbers the cap's logarithm runs on a straight line. The highest true claims come from 3 million boards of real games and 4,000 games that began at luck +20, and three networks agree on them to about 10%. **What it can't catch:** wild claims below it, mostly of 1 to 3% with fewer than about 40 to come.

**In `boards.json`:** `board` has 20 rows from the top, the leftmost cell worth 512. `raw` and `raw_mirrored` are the network's own output. `claim` is the chance by the rule above, after the cap, not yet x 12.25. `shown` is the chance to show. `chances` is for I O J L S Z T, what luck goes by. `shown_before` is what today's network and curves show. All are by the 16-bit file, which moves claims by 0.14% of themselves, and at most by 0.4% where they're over 0.1%.

**The empty board** shows 1.117% (1.079% today). Its raw output is 2.2024.

**A board and its mirror image** get the same number, but for a few close to the end: a slide or turn under a roof can work on one side only.
