

### The tradeoff, added 27 December, 00:10 UTC, before any of its test boards was made

The coordinator passed on a wish of Andrew's: show where the better move depends on the trick rate, and why. Each network gives points and danger apart, so a different price on dying makes it a safer or a greedier player. I asked A, B, D and E about a third of the finding boards at their prices for 30 and for 50%.

- Between 30 and 50% a network changes its pick on 16 to 17% of boards. Most of those are close calls that the others don't share.
- Best burn against best wait: at least three of the four go from burning at 30% to waiting at 50% on 213 boards, and the other way on 39.

**The rule** ([`tools/guide/tradeoff.py`](tools/guide/tradeoff.py)): nothing covered, four or more rows ready, no trick on offer, a column at least 10 high. The smoothest landing that clears two or three lines, against the smoothest that clears nothing and stays off column 9, where waiting leaves the stack at least 2 rougher. On 66 such finding boards the four burn 67, 65, 56 and 89% of the time at 30%, and wait 76, 76, 79 and 55% at 50%. I chose the limits (10, 4, 2) from a small table of others, so expect less on new boards.

**The reason to test:** burning costs part of a trick at any rate. What it buys is safety, worth more to a player who prices it higher.

**Test:** new boards from all six networks (seed 7001), one in 20 pieces, at the same four levels of care. C joins at both rates. F joins at 30 and 40% only, as it can't play at 50% (it tops out near 49).

**It holds** if, on average over the networks, they burn on at least 60% at 30% and wait on at least 60% at 50%, every network burns more at 30% than at 50% by over two errors, and pairs that go the expected way in all but one network outnumber the reverse by at least five to one. **Worth telling** if playing on from 400 pairs, by A, D and E at both prices, shows burning costs tricks and lowers the danger, each by over two errors. Danger is topping out in 100 pieces, plus what the networks that didn't play say of the final board.

**Also added:** the vote of E doesn't count on rules about the open column, because E was taught to keep one. And a network that keeps its open column on the left (the start with seed 93, set aside earlier for no fault, now trained on) judges the mirrored boards of rule 1.
