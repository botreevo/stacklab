# Porting the perfect-ten dealer, chance and warnings

Everything `ten-luck.js` does, in enough detail to write it again without reading it. `ten-luck.js` stays the reference, and [`ten-parts.json`](ten-parts.json) has examples for every part below. What it's for and how well it does is in the [README](README.md#luck-for-a-perfect-ten).

A **perfect ten** is ten Tetrises in 100 pieces, the last piece finishing the tenth and leaving an empty board. **Pieces** are in the app's order, I O J L S Z T, numbered 0 to 6.

**A state** is a board of 20 rows, how many pieces are **still to come**, n, and the Tetrises made so far. Watch the count: before dealing, n counts the piece about to be dealt. After that piece lands, it's one less.

## 1. Is ten still possible?

Count the board's filled cells, c. Ten needs every cell to go in a Tetris, so:

- c + 4n must be a multiple of 40. Call the result m = (c + 4n) / 40, the Tetrises still to make.
- m + Tetrises made = 10.
- m is at most n.
- The stack's height is at most 4m, and at most 15.

If any of these fails, the chance is **0**. If they hold and n = 0, it's **1**.

A landing that clears one, two or three lines ends the hope of ten too, and so does one that leaves a block above row 15. Leave those out everywhere below.

## 2. Landings

Every place a piece can come to rest by dropping, sliding and turning, without kicks: the app's `board.placements(piece)`. Two ways to reach the same board count once.

## 3. The network

It gives the chance for a board **after a landing**, with n pieces to come after it. The shape is the app's own (`ValueConfig.standard()`, one head).

**The file:** `WTCK`, then 32-bit little-endian whole numbers: the version, and 12 for the number of arrays. Each array is the length of its name, the name, the number of dimensions, the dimensions, and then the weights, row by row. In version 1 a weight is a 32-bit float. In version 2 each array starts with one 32-bit float, its unit, and each weight is a signed 16-bit whole number times that.

| Array | Shape |
|---|---|
| `conv/kernel`, `conv/bias` | 4 × 3 × 1 × 16, 16 |
| `rows/kernel`, `rows/bias` | 1 × 10 × 16 × 24, 24 |
| `cols/kernel`, `cols/bias` | 18 × 1 × 16 × 16, 16 |
| `dense1/kernel`, `dense1/bias` | 607 × 64, 64 |
| `dense2/kernel`, `dense2/bias` | 64 × 64, 64 |
| `out/kernel`, `out/bias` | 64 × 1, 1 |

**The sums,** with act(x) = x if x > 0, else 0.05x:

1. The board, top row first, with a column of 1s either side and a floor of 1s: 21 × 12, filled cells 1.
2. `conv` over it, 4 rows by 3 columns, no padding, then act: 18 × 10 × 16.
3. `rows`: for each of the 18 rows, all 10 columns and 16 channels into 24 numbers, then act. 432 numbers, row by row.
4. `cols`: for each of the 10 columns, all 18 rows and 16 channels into 16 numbers, then act. 160 numbers, column by column.
5. The pieces to come, 15 numbers: with c = 13 ln(1 + n) / ln 341, exp(-(j - c)² / 2) for j from 0 to 13, then n / 340.
6. h = act(`dense1` of those 607 numbers, in that order). g = act(`dense2` of h).
7. z = `out` of (g + h).

**The chance is exp(z - 10)**, with z kept between -8 and 10. It counts every piece to come as an even 1 in 7. The ending makes the real one bigger (part 6).

## 4. The last Tetris, exactly

With **m = 1 and n at most 8**, don't ask the network. The rest of the game can be tried out in full, thanks to one rule that rejects hopeless boards at once.

The board is its four lowest rows, 40 cells, of which 40 - 4n are filled. No row may fill up before the last piece, which must be an I standing in a column that's empty all four rows. So:

> **The rule of four.** Some column must be empty in all four rows, such that every connected gap to its left, and every one to its right, is a multiple of four cells. (Connected: side by side or one above the other, within the four rows, not through that column.) If no column will do, the chance is 0.

It holds because pieces can't cross the column, can't join two gaps, and each fill exactly four cells. It doesn't make a board winnable, as pieces must still be able to get in. It throws out nearly every hopeless board without a search.

**The search.** V(board, n) is the chance with the game's own ending in it. W(q) is the best V(after, n - 1) over the landings of piece q that stay within the four rows, fill no row and pass the rule of four, or 0 if there are none:

| n | V |
|---:|---|
| 1 | 1 (only the I is missing) |
| 2 | 1 if any piece has W above 0, else 0 |
| 3 | the sum of W over the seven pieces, divided by 4 |
| 4 to 8 | the sum of W over the seven pieces, divided by 7 |

With n = 3 or less every V is a whole outcome, so W is 1 at the first landing that works.

**Remember every board's V**, 0 included: the same boards come up again and again. n follows from the number of filled cells, so the board alone is the key. A table with open slots, 8 bytes for the board and 4 for V, is enough. The worst board with 8 to come needs about 26,000 of them.

**In the plain chance's terms**, to compare with the network's: divide V by 12.25 for n of 3 or more, by 7 for n = 2, by 1 for n = 1.

**Don't use mirror images to save work.** S and Z don't turn in mirror-image ways in this game, nor does the I, so a board and its mirror image can have different chances. `ten-parts.json` has a pair where one is winnable and the other isn't.

**Working ahead.** With 8 to come it can take a noticeable while on a phone. Everything remembered is still good if a search is cut short, so run it a few milliseconds at a time while the player thinks: for every landing of the piece in play, the search from there. When it isn't done in time, use the network for that draw.

## 5. Dealing: `odds`

For a state with n pieces to come, the one about to be dealt included, and a level:

1. **Power** by level, on a straight line between: 0, 0.02, 0.045, 0.09, 0.15, 0.22, 0.285, 0.36, 0.455, 0.55, 0.75 for levels 0 to 10. Past 10 it's 0.75 × 1.25^(level - 10), at most 750,000.
2. At power 0, all seven odds are 1/7. Stop.
3. **Each piece's chance** is the best plain chance over its landings, with n - 1 to come after it: exact by part 4 if m = 1 and n is at most 8, else the network's. With 9 to come it's the network's too, although the boards after the landing could be solved: all seven pieces' landings together would take seconds.
4. If all seven are 0, ten is gone: all odds are 1/7. Stop.
5. Divide by the biggest. If n is more than 3, raise anything under 0.001 to 0.001.
6. Raise each to the power, except that 0 stays 0. Divide by their sum.

The last two pieces are the game's to deal, not these odds'.

## 6. The chance to show: `chance`

**For the board after the last piece placed,** n still to come, the next piece not counted even if the player can see it. It's how often our best player (part 8) gets there from here at luck 0, with the last three pieces dealt by the game: with 3 to come each piece that can still work comes 1 time in 4 and the others share the rest, with 2 to come it's the one that works, and the last is an I.

1. If ten is gone (part 1), 0. If n = 0, 1.
2. If m = 1 and n is at most 8, it's V from part 4. Done. With n of 2 or less, count every landing of every piece.
3. If m = 1 with 9 or 10 to come, it's the network's chance × 12.25, no more than 1. The network was taught those exactly. Done.
4. If m = 2 or 3 and n is at most 9, count it exactly as in part 7, within 20,000 boards. If that succeeds it's the answer. Done.
5. **More than 20 to come:** x = the network's chance × 12.25, and the table is `shown.far`.
6. **20 or fewer:** x = the average of part 7, and the table is `shown.near`. If x is 0, the answer is 0.
7. Multiply x by exp(w), with w read from that table in `ten-parts.json`. Its rows are pieces to come (`shown.left`), its columns ln x (`shown.ln`). Between them, use a straight line in both directions. Beyond the edges, use the edge.
8. No more than 1.

It isn't the number to deal by, nor to compare landings by: that's part 7.

## 7. What a landing keeps: `rate` and `look`

For warnings. Each landing of the piece in play gets the chance of a perfect ten after it, and what it keeps is that over the best one's.

**The average one piece ahead.** For a board with n to come: for each of the seven next pieces, the best chance over its landings, exactly as for dealing (part 5, step 3), but see the end of this part. Add the seven, divide by 7, multiply by 12.25 (7 with n = 2). No more than 1. No table is applied, as it would be the same for all landings.

**Counting exactly** is better, and possible with 9 or fewer to come and two or three Tetrises to make, or 8 or fewer with one:

- m = 1: V from part 4. With 9 to come only for a landing that has just made a Tetris, when others still have two to make. If all landings have m = 1 and 9 to come, take the averages.
- m = 2 or 3: try everything. V(board, n) is as in part 4, but with every landing on the 4m lowest rows that fills no row, or exactly four. After a Tetris, m is one less, and at m = 1 go on with part 4 and its rule. If n is less than m, V is 0.
- **Throw out dead boards by the rule of wells,** below, before counting or remembering them: V is 0. It saves about 40 times the work, and only with it is 9 to come quick enough.
- Remember every board here too, all 4m rows of it. **Count the boards remembered,** and give up when they pass a limit (20,000 in `ten-luck.js`, a fraction of a second).

> **The rule of wells.** Look at the 4m lowest rows. Pick four rows that touch and a column empty in all four: a well, where one I will stand. Take those four rows away, so that the rows above and below them touch, and pick the next well in what's left, until m are picked. All other empty cells must then be filled by whole pieces. So every connected gap of them, wells left out, must be a multiple of four cells. If no choice of wells will do, V is 0.
>
> Connected means side by side in a row, or one above the other in two rows that touch now or that came to touch when wells were taken away.

It holds because rows only go four at once, by an upright I, and any other piece lands within one such gap. For m = 1 it's nearly the rule of four. Try the choices one by one and stop at the first that works: a live board has one early, and a dead one seldom has many wells to try.

**Never compare a counted chance with an average.** `rate` counts all landings within one limit, or else takes the average for all of them. It says which in `exact`. For the average, `rate` and `look` ask the network with one Tetris to make too, so that all landings are measured alike and it stays quick. (`chance` counts those out, as in part 5.)

## 8. The best player's landing: `best`

What `chance` is the chance of. `searched` in `ten-parts.json` has 34 examples, 26 of them where this isn't the network's own first choice, with the chance to show after it.

- **10 pieces left or fewer,** the one in play included: count every landing as in part 7, within 20,000 boards, and play the best. If the count doesn't finish, put the landings in order: the best three by plain chance that are above exp(-1) times the best, by A(board, n, 1) below, then the rest by plain chance. Play the first that can still make ten. To see whether one can, try pieces and landings as in the count, but stop at the first way that ends in a ten.
- **11 left or more:** the search below. n is the pieces to come after the landing, so 10 or more.

1. **Five landings.** Take the plain chance of each landing. Keep the best five, and of those the ones above exp(-1.5) times the best. If only one is left, play it.
2. **Look at each two pieces ahead:** A(board, n, 1), below. The best by that is the leader.
3. **Look at near ties three ahead.** If other landings are within a factor exp(-0.03) of the leader, work out A(board, n, 2) for them and the leader, and play the best. Otherwise play the leader.

**A(board, n, d):** if m = 1 and n is at most 8, it's the plain chance, exactly (part 4). Otherwise, the average over the seven next pieces of:

- d = 0: the best plain chance over that piece's landings, with n - 1 to come after them;
- d above 0: the best A(after, n - 1, d - 1) over at most three landings of that piece, the best by plain chance and above exp(-1) times the best of them.

A piece with no landing counts 0. The ending's 12.25 isn't needed, as it's the same for all.

**The pruner** says which landings of the seven next pieces to look at in A, at every depth. The five in step 1 don't use it. `ten-pruner-16.weights` has the format of part 3 and [the shape and outputs of the app's own pruner](../app/README.md#the-pruners-inputs-and-outputs): 128 hidden numbers, a leak of 0, and 380 outputs, one for each landing. It was made for the 130-line game, so it's told L lines left, where L = (filled cells + 4n - 60) / 10, rounded down, at least 1, and n is what's to come on the board it looks at. Its three extra inputs are L / 130, min(L, 10) / 10, and 1 if L is at most 4. Turn the outputs of the landings a piece can reach into shares that add up to 1 (softmax), and take the landings from the biggest share down until they add up to 0.95 or there are 8. Landings that lose the ten take their share and their place too, and are then left out.

**Remember** every plain chance and every A during one move: the same boards come up again and again.

**With a time limit, how well it plays depends a little on how fast the phone is,** and the same position can get another landing the next time. The examples are without one.

- **11 left or more:** stop when time is up, in the middle of a round too, also while solving a last Tetris exactly. If step 3 isn't done, play the leader of step 2. If that isn't done either, play the network's first.
- **10 left or fewer:** put the landings in the order above first, with the network's chance everywhere, also where part 4 has exact ones. Then count them in that order. When the time or the boards run out, play the best of those counted, if one has a chance. Else go through the order for the first that can still make ten, as above. So it never gives up a ten that another landing keeps. Keep what's been counted for the next move. `ten-luck.js` stops counting at 9 tenths of the time.
- **`chance`:** work out the number from the curve first, by the network alone, then count, and show the count if it's done in time.

## Matching the examples

Sums in 32-bit floats agree with 64-bit ones to about 0.00001 in z. Odds should match to within 0.00001 and chances to within a part in 100,000.
