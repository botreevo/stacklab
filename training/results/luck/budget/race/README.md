# Luck from a budget, for the race to ten Tetrises

**[The endless game's table](../endless/table.txt), unchanged, and [the endless game's rule](../endless/README.md#the-rule).** There is no table for races. Only what a piece is worth is different.

- **What's saved starts at 0** when the race starts. Each piece adds c = (0.0425 x level)² before it's dealt, and the deal takes off the mean square of its seven x's, known before the piece is drawn. A top-out doesn't touch it. What's left when the race ends is lost.
- **A piece's worth** is less the fewest pieces still needed after any of its landings, over 14.5. That's about how many pieces a Tetris takes in a fair race, so worths are in Tetrises, as the table is.
- **Pieces still needed** come from the race network's second output, told how many Tetrises are left after the landing. Take the board both ways round, and read that output from the side whose first output is better. It counts as at least 1.
  - A landing that makes the last Tetris: 0.
  - **However bad a landing's forecast is, it counts,** so long as the board lives. Until 29 December none counted as worse than an empty board, and on rough boards the deal was often exactly even ([why it changed](../../../../RESULTS.md#luck-on-rough-boards-in-the-race-and-co-op-it-no-longer-goes-silent)). **A piece that can't live,** as all its landings top out or it has none, counts as an empty board with the whole goal to make, or as the worst of the seven if that's worse. Otherwise the piece that ends it would look like the best one on a bad board. If some landings of a piece live, only those count.
- At level 0 the deal is fair.

| File | What it is |
|---|---|
| [`examples.csv`](examples.csv) | 98 deals at 14 levels with their exact answers |
| [`examples-boards.csv`](examples-boards.csv) | 90 deals from real boards, rough ones among them, at 9 levels |
| [`tools/pursedeal.py`](../../../../tools/pursedeal.py) | The rule in plain Python, for both games |
| [`check.csv`](check.csv) | Every run of the check |
| [`jumps.txt`](jumps.txt) | How the odds move with the level |

**A line of `examples.csv`:** the level, then `saved`, what there is to spend with this piece's c already added. `needed0` to `needed6` are the pieces still needed after each piece's best landing, so its worth is less that over 14.5. `x0` to `x6` are the answer, `odds0` to `odds6` go as e^x, and `cost` comes off `saved`. The seven are in the order given. The rule doesn't care which piece is which.

**A line of `examples-boards.csv`:** as [co-op's](../shared/README.md#a-line-of-the-examples): the board, 20 rows from the top in 3 hex digits, the Tetrises still to make, the level, what there is to spend, the seven worths (less the pieces needed, over 14.5), the x's, the cost, and 1 for each piece that can't live. The pieces are in the order IOJLSZT.

[The marks](../../../../PLAN.md#luck-from-a-budget-in-every-mode-the-endless-game-first-fixed-29-december-0100-utc-after-trials-to-build-it-and-before-any-game-of-the-check) and [the result](../../../../RESULTS.md#one-luck-table-for-the-endless-game-and-the-race).
