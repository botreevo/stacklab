# The freak game: a hopeless board called a sure thing

Deal 57,034,281, played by `ten-ending-4` with today's search and pruner, without the limit (`BELIEVE`). The replay repeats the stored game exactly: every move's chance and luck, bit for bit. All 33 boards are in [`freak-game.json`](freak-game.json).

## The board with the largest claim

After 16 pieces, 84 still to come, **no Tetris made**. The stack touches the ceiling, 15 rows. In hand: T. Next: Z.

```
row 15  ......####
row 14  .........#
row 13  .........#
row 12  .......#.#
row 11  .......###
row 10  ........##
row  9  ........##
row  8  ........#.
row  7  ........#.
row  6  ..####..#.
row  5  #.####..#.
row  4  #########.
row  3  #########.
row  2  #########.
row  1  #########.
```

| | Chance of a perfect ten here |
|---|---|
| `ten-ending-4`, plain claim | 0.7129 |
| the same x 12.25, for the game's ending | **873%** |
| what an app with that network would show, capped | 99.9% |
| the app's present network (`app-luck/ten-value-16.weights`), either way round | 0.00002%, the lowest it can say |
| **Played out from this board** | **0 of 10,000 games kept any chance, so under 0.03%** (95%) |

- The 10,000 were played on with new pieces by `ten-ending-4` with its new pruner and the limit on, about 13 moves each. None made even one Tetris. Another 2,000 by the original player, without the limit: the same.
- So the honest figure is what these players can do. It isn't a proof that no play at all could save the board.

## Before and after

"Claim" is x 12.25. The app's column is its present network, the larger of both ways round.

**Piece 12, I, 88 to come: claim 0.0218%**, app 0.00028%

```
..........
.........#
.........#
.........#
.........#
.........#
........##
........#.
........#.
.....#..#.
..##.#..#.
..#######.
#.#######.
#########.
#########.
```

**Piece 13, J, 87 to come: claim 0.03019%**, app 0.00025%

```
..........
.........#
.........#
.........#
.........#
.........#
........##
........#.
........#.
..####..#.
..####..#.
..#######.
#.#######.
#########.
#########.
```

**Piece 14, I, 86 to come: claim 43.63%**, app 0.00013%

```
......####
.........#
.........#
.........#
.........#
.........#
........##
........#.
........#.
..####..#.
..####..#.
..#######.
#.#######.
#########.
#########.
```

**Piece 15, S, 85 to come: claim 617.8%**, app 0.00002% (its lowest)

```
......####
.........#
.........#
.......#.#
.......###
........##
........##
........#.
........#.
..####..#.
..####..#.
..#######.
#.#######.
#########.
#########.
```

**Piece 16, S, 84 to come: claim 873.3%** (the largest), app 0.00002% (its lowest)

```
......####
.........#
.........#
.......#.#
.......###
........##
........##
........#.
........#.
..####..#.
#.####..#.
#########.
#########.
#########.
#########.
```

**Piece 17, T, 83 to come: claim 19.03%**, app 0.00002% (its lowest)

```
......####
.........#
.........#
.......#.#
.......###
........##
........##
........#.
.#......#.
######..#.
######..#.
#########.
#########.
#########.
#########.
```

**Piece 18, Z, 82 to come: claim 48.22%**, app 0.00002% (its lowest)

```
......####
.........#
.........#
.......#.#
.......###
........##
.#......##
##......#.
##......#.
######..#.
######..#.
#########.
#########.
#########.
#########.
```

**Piece 19, T, 81 to come: claim 20.89%**, app 0.00002% (its lowest)

```
......####
.........#
.........#
.......#.#
#......###
##......##
##......##
##......#.
##......#.
######..#.
######..#.
#########.
#########.
#########.
#########.
```

**How it ended:** no Tetrises. The claim fell to 19% with the next piece (T), was 48% and 21% after the two after that, and then 0.2%. After 33 pieces, with 67 to come, a ten was proved impossible and the game was stopped.

## What fools it

**What's shown: the flat I on the ceiling, at the right edge, sets it off.** It's piece 14 above. Laying it took the claim from 0.03% to 44%.

| Change to the board | Claim |
|---|---|
| As it was | 873% |
| Without the flat I on top (and one more piece to come) | 0.002% |
| The flat I one column to the left | 58% |
| The flat I anywhere further left | 0.0003% or less |
| Without the S pieces 15 or 16 | 70%, 618% |

- **The claim is brittle.** Moving any one filled cell to any one empty place gives 5,504 boards. Half of them get 0.00002%, the lowest it can say, and 83% get under 1.2%.
- **Why that shape fools it isn't known.** It isn't simply that the stack touches the ceiling: 5.6% of 2.6 million boards from its own games do. My guess is that such a tower with a roof never came up in training, so nothing corrected the network there. That guess is untested.
