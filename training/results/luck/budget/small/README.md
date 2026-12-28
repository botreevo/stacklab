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

## Where it stands

Development hunts by the app's kind of player, one piece ahead with no search: 2,000 a level above 0 and 1,000 below. The final check, on new hunts, is still to come.

| Level | Tens | Push used by hunts that reach the end | By all |
|---:|---:|---:|---:|
| +5 | 34.1 ± 1.0% | 97% | 90% |
| +7 | 66.4 ± 1.0% | 96% | 94% |
| +10 | 94.5 ± 0.4% | 94% | 94% |
| +12 | 97.6 ± 0.3% | 90% | 90% |
| +15 | 99.3 ± 0.2% | 78% | 79% |
| +17 | 99.8 ± 0.1% | 74% | 74% |
| +20 | 99.7 ± 0.1% | 68% | 68% |
| -1 | 0.08 ± 0.05% | | 56% |
| -2 | 0.01 ± 0.01% | | 51% |
| -5 | 0 | | 44% |
| -10 | 0 | | 66% |

+5 and +7 were played with step 3's constant at 0.00003, which makes no difference that shows below +15. No hunt went over its budget.
