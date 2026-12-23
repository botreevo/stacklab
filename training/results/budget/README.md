# Kind and unkind pieces on a budget: results so far

The game and the plan are in [plan.md](plan.md).

## Is one piece usually to be avoided, or wanted?

Mostly neither. **On 67 to 79% of boards no single piece stands out. One piece is wanted on 15 to 29% of them, nearly always the I, and one is to be avoided on 4 to 9%, mostly S or Z.** The weakest networks have the most pieces to avoid: 9% at 1,003 and 238 weights against 4% at 51,898.

Every 7th board of 256 races of 340 even pieces a player, by what the player's own network expects from each piece to the end of the race, in points on the normal scores. "Avoid" means the worst piece is at least as far below the second worst as that is below the best; "wanted" is the mirror of it. The slipping players are the 51,898-weight network, and its values take no account of its slips. [All numbers](worths.csv), [`tools/worths.py`](../../tools/worths.py).

| player | avoid | wanted | neither | +3 for one piece | -3 | +30 | -30 |
|---|---|---|---|---|---|---|---|
| 51,898 | 3.8% | 29.4% | 66.8% | +39 | -44 | +135 | -113 |
| 13,342 | 5.3% | 21.1% | 73.7% | +45 | -49 | +149 | -132 |
| 4,178 | 4.9% | 20.6% | 74.4% | +46 | -50 | +153 | -135 |
| 1,003 | 8.9% | 22.1% | 69.0% | +48 | -51 | +156 | -142 |
| 238 | 9.4% | 19.1% | 71.5% | +51 | -53 | +160 | -151 |
| 51,898, slips 5% | 4.6% | 20.3% | 75.0% | +64 | -70 | +211 | -187 |
| 51,898, slips 10% | 5.2% | 15.5% | 79.3% | +96 | -103 | +309 | -279 |
| 51,898, slips 20% | 4.1% | 16.5% | 79.4% | +112 | -122 | +373 | -326 |

The last four columns are the points one piece dealt on that budget is worth, with even odds after it. So for a single piece the two signs are nearly equal: unkind is a little stronger up to about 3, kind above 10.

## Teaching a player and a modifier together: it fails

**A player taught on fixed budgets beside the network that spends them (the dealer) comes out worse than one never taught them, and neither remedy fixes it.** On unkind budgets it makes almost no Tetrises: at -3, 0.0 to 0.3 a race against 6 to 9 for the untaught control facing the very same dealer. On kind budgets it gains up to 2.

Two seeds each of the 13,342-weight network. The player learns for 3,900 further updates while the dealer learns beside it; the control had the same 3,900 at even odds only. Three ways to teach:

- **half zero**: half the races are at even odds, the rest on budgets up to 30;
- **80% zero**: four races in five are at even odds;
- **frozen**: starting from the finished control, only the 256 weights that read the budget learn, so play at even odds cannot change. It is exactly the control's, race for race.

Tetrises a race at even odds, seed 1 / seed 2. 4,096 races of 340 pieces (standard error .05) and 2,048 of 1,000 (.14):

| taught | 340 pieces | 1,000 pieces |
|---|---|---|
| half zero | 15.87 / 15.95 | 46.97 / 47.66 |
| 80% zero | 16.46 / 16.80 | 48.69 / 49.73 |
| frozen | 17.01 / 17.06 | 50.69 / 50.45 |
| no budgets | 17.01 / 17.06 | 50.69 / 50.45 |

Tetrises in 340 pieces on each budget, seed 1 / seed 2, 1,024 races each, standard errors at most .17. Each pair of columns faces the dealer trained in that way:

| budget | half zero | its control | 80% zero | its control | frozen | its control |
|---|---|---|---|---|---|---|
| -30 | 0.01 / 0.03 | 3.61 / 3.88 | 0.00 / 0.01 | 0.93 / 0.97 | 0.01 / 0.05 | 2.93 / 8.44 |
| -10 | 0.00 / 0.01 | 6.74 / 6.45 | 0.00 / 0.00 | 4.50 / 2.20 | 0.00 / 0.03 | 8.56 / 4.16 |
| -3 | 0.03 / 0.26 | 6.42 / 6.59 | 0.05 / 0.21 | 6.17 / 6.34 | 0.00 / 0.00 | 8.52 / 6.92 |
| -1 | 7.15 / 4.48 | 11.11 / 11.14 | 7.23 / 6.68 | 11.10 / 11.01 | 0.07 / 0.05 | 12.11 / 11.11 |
| 1 | 19.89 / 19.91 | 19.98 / 19.94 | 19.91 / 20.52 | 19.71 / 19.85 | 20.55 / 20.04 | 20.04 / 19.85 |
| 3 | 23.86 / 23.64 | 22.91 / 22.61 | 23.69 / 24.11 | 22.71 / 22.90 | 23.95 / 22.82 | 23.27 / 22.78 |
| 10 | 28.83 / 29.03 | 27.21 / 26.96 | 28.02 / 28.73 | 26.69 / 26.96 | 27.66 / 25.58 | 27.53 / 27.09 |
| 30 | 30.55 / 31.57 | 29.48 / 29.52 | 30.04 / 30.51 | 28.90 / 29.29 | 29.89 / 26.24 | 30.23 / 29.01 |

Percentage of those races topped out:

| budget | half zero | its control | 80% zero | its control | frozen | its control |
|---|---|---|---|---|---|---|
| -30 | 19 / 25 | 42 / 53 | 32 / 64 | 83 / 86 | 100 / 97 | 33 / 21 |
| -10 | 2 / 5 | 38 / 23 | 8 / 18 | 34 / 49 | 100 / 94 | 17 / 30 |
| -3 | 1 / 1 | 8 / 10 | 7 / 1 | 9 / 9 | 70 / 12 | 6 / 9 |
| -1 | 0 / 0 | 2 / 1 | 0 / 0 | 1 / 1 | 1 / 0 | 1 / 1 |

What that says:

- **80% zero pays for its protection and is not protected**: it still gives up .54 and .26 Tetrises a race at even odds.
- **Frozen protects even odds completely but doesn't learn to play unkind pieces.** At -10 it tops out in 100% and 94% of races, the control in 17% and 30%. My guess is that 256 weights are too few to say what a board is worth on another budget; I haven't tested that. It isn't even clearly better on kind budgets.
- **Part of the collapse was asked for.** The price of topping out here was 3,000 Tetrises, so a player that gives up 5 Tetrises to avoid a 1% chance of topping out is doing what it was paid to do. With half zero and with 80% zero it does top out less than the control. That can't explain the frozen player, which at -10 and -30 loses both ways.
- The next try should be a small extra layer that learns beside the frozen network, starting from a race network with a clock, and paid in Tetrises.

[Every number](trained.csv). The networks are `models/budget-s8-*`; the recipe is [`tools/budgettrain.sh`](../../tools/budgettrain.sh).

## Two players on different budgets: how often the same piece?

**In 93% of deals when a strong player meets a small network it's level with, and in 81 to 88% when the budgets are further apart. It stays the same from start to end. But for judging a match it's worth little: sharing pieces saves at most a quarter of the games.**

Each race has one set of seven random numbers a piece, shared by both players, and each is dealt the piece whose number over its own odds is smallest. 2,048 games of 340 pieces a match, against dealing them separately. "Could be" is the most that any dealing could reach at those odds. The error is of 1,000 games; the level games are settled by the earlier last Tetris.

| match, with budgets | first wins | same piece | could be | error of win share, shared / separate | of Tetris difference | drawn, shared / separate |
|---|---:|---:|---:|---:|---:|---:|
| 51,898 at 0, 1,003 at +1 | 49.9% | 92.8% | 93.4% | 1.54 / 1.58% | .138 / .157 | 4.7 / 0.5% |
| 51,898 at -0.5, 1,003 at +0.5 | 23.6% | 92.2% | 94.9% | 1.32 / 1.37% | .172 / .187 | 2.0 / 0.2% |
| 51,898 at -1, slipping 5% at +1 | 46.9% | 87.5% | 91.3% | 1.57 / 1.58% | .248 / .259 | 0.6 / 0.3% |
| 51,898 at -3, slipping 10% at +1 | 49.6% | 81.4% | 85.0% | 1.53 / 1.54% | .141 / .146 | 5.9 / 4.7% |
| 51,898 at 0, 1,003 at 0 | 90.2% | 100% | 100% | 0.92 / 1.09% | .170 / .193 | 1.3 / 0.1% |

- **The same piece is as common in the last 140 pieces as in the first 20,** within a point, though the two boards have long since parted.
- **Shared pieces make more draws,** up to 4.7% against 0.5%: with the same pieces both often make their last Tetris on the same I.
- So the reason to share pieces is that it feels fair, not that it makes matches easier to measure.

[All numbers](pairs.csv), [`tools/pairdeal.py`](../../tools/pairdeal.py).
