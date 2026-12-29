# The best solve in a small table: luck for the 100-piece hunt

Every hunt has a fixed budget of push, set by its level. At each deal the dealer picks the odds that make the most of the chance of a ten (below level 0, the least), counting what the push spent now would have been worth later. It never spends more than the budget.

| File | What it is |
|---|---|
| [`up.txt`](up.txt) | The table above level 0 |
| [`down.txt`](down.txt) | The table below level 0. At level 0 the deal is fair |
| [`examples.csv`](examples.csv) | 108 deals at 12 levels with their exact answers, to check a port against |
| [`tools/smalldeal.py`](../../../../tools/smalldeal.py) | The rule in plain Python, to port from |
| [`src/smallbudget.h`](../../../../src/smallbudget.h) | The same in C, which played the hunts. It matches the examples to the last digit given |

The two tables are 16 KB together with gzip, where the full table above 0 alone is about 600 KB.

## The rule

**The budget.** A hunt starts with 98 x (0.0425 x level)². A deal costs the mean square of its seven x's, which comes off the budget.

**What a deal needs:**

- **q,** for each of the seven pieces: 12.25 x the network's chance of a ten after that piece's best landing, at most 1. It's 0 for a piece that ends the hope.
- **h,** the pieces still to come, the one being dealt included. The first deal with luck has h 100, the last from the table h 4. Then comes the third from last, h 3.
- **The budget left,** and which side of 0 the level is on.

**What the table holds.** The log odds of a ten, ln(V / (1 - V)), in hundredths, by h, by b (the root of the budget left) and by ln q. The first line has the three sizes, the next three the knots of h, b and ln q. Then come the numbers: for each h, for each b, a line over ln q. Read straight between two h's, and by a smooth curve that never overshoots (Fritsch and Carlson) over ln q and over b. Outside the knots, use the nearest.

**With h 4 there's no table.** V is known exactly: q is a quarter, a half, three quarters or 1, and ln odds = ln(q / (1 - q)) ± b / root(q (1 - q)), plus above level 0. Take q under 0.2 as no hope and over 0.99 as certain.

**The deal.** Start with every x at 0, then 60 times, counting n from 0:

1. b = root(budget - mean square of the x's), and at least a thousandth of root(budget).
2. For each piece, V and its slope in b. The pieces' odds p go as e^x.
3. e = sum of p V. rate = sum of p x slope / (2 b), what a little more budget is worth. Above level 0 add 0.00001 e². Without it, a hunt that's as good as won spends on next to nothing, and its odds jump between levels.
4. Each x's aim is 7 p (V - e) / (2 rate), kept within -12 and 12, less the average of the seven aims.
5. Move each x 4 / (8 + n) of the way to its aim. With steps that stay large, a few deals never settle and flip between two answers. If the mean square is now over the budget, scale the x's down to it.

Then deal by odds e^x. All in 64-bit numbers.

**The third from last.** Of the four types that can still come, w lead to a ten. If w is 1 to 3, spend all that's left: y = root(budget / (w/4 (1 - w/4))), negative below level 0, and a type that leads to a ten comes with odds w / (w + (4 - w) e^-y). Otherwise nothing is left to choose.

## The final check: every mark met

New hunts by the app's kind of player, one piece ahead with no search, 2,000 a level, the same for both tables. The marks were [fixed first](../../../../PLAN.md#the-best-solve-in-a-small-table-fixed-28-december-0033-utc-before-any-of-the-new-hunts).

| Level | Tens, small table | Tens, full table | Small less full | Budget used by hunts that reach the end | By all | Typical luck, 1 in |
|---:|---:|---:|---:|---:|---:|---:|
| 0 | 0.29 ± 0.09% | | | none | none | 1 |
| +1 | 2.0 ± 0.3% | 1.9% | +0.2 ± 0.2 | 99% | 82% | 1.03 |
| +2 | 4.5 ± 0.4% | 4.4% | +0.1 ± 0.3 | 99% | 81% | 1.3 |
| +5 | 35.6 ± 1.0% | 35.8% | -0.3 ± 1.2 | 98% | 90% | 16 |
| +7 | 66.2 ± 1.0% | 65.4% | +0.9 ± 1.2 | 97% | 94% | 430 |
| +10 | 94.7 ± 0.4% | 93.3% | +1.5 ± 0.6 | 94% | 94% | 73,000 |
| +15 | 99.7 ± 0.1% | 99.5% | +0.2 ± 0.2 | 79% | 79% | 10 million |
| +20 | 99.5 ± 0.2% | 93.1% | +6.3 ± 0.6 | 70% | 70% | 23 million |

- **No hunt goes over its budget,** and at 0 every deal is exactly fair.
- **+20 is mended.** The full table loses 7 hunts in 100 there, more than at +15. It thinks nearly any position can still be saved with that much push left, so it leans too late once the chance is sliding. The network overrates the piece it likes best on such boards. The small table's high levels are fitted mostly on hunts played there, which show it.
- **At +15 and +20 some push is left** because the ten is already safe.
- **No jump between levels** while there's hope. With the level in steps of 0.01, on 13,356 boards, no piece's odds move by more than 0.036 in a step. On boards where the ten is as good as gone (best q under 0.00001, 334 more) they can jump, by up to 0.6.
- **A first check** met every mark but that one, on 9 boards of 13,380. The solver's steps were too large to settle there. They're smaller now, and the table above is the second check, on hunts of its own. The searching player played the first: 41.2 ± 1.4% at +5, 95.8 ± 0.5% at +10 and 99.9 ± 0.1% at +20, 1,000 hunts each.

**With three kinds of player,** one of them careless, [no hunt goes over either](../../../../RESULTS.md#the-hunts-luck-solver-keeps-every-hunt-within-its-levels-budget-whoever-plays-the-approved-rule-gives-a-loose-player-far-more) ([figures](three-players.csv)).

**Below 0** isn't needed for this hunt, and wasn't part of the marks. From the first check, 2,000 hunts each: tens at -1 are 0.11 ± 0.05%, at -2 0.05 ± 0.03%, and none at -5 and -10. Hunts spend 56, 52, 44 and 66% of the budget, and none goes over. They end after 58, 54, 45 and 32 deals. The full table spends only 10% at -10.

[First check](check-1.csv) and its [jumps](jumps-1.txt), [second](check-2.csv) and its [jumps](jumps-2.txt), [`tools/smallfinal.py`](../../../../tools/smallfinal.py), [`tools/smallcheck.c`](../../../../tools/smallcheck.c). The tables are made by [`tools/smallbudget.c`](../../../../tools/smallbudget.c). When they were made, step 3's constant was 0.00003 and the solver took its older steps. Making them again gives slightly different numbers.
