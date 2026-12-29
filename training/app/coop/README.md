# The network for co-op to more than ten Tetrises

Co-op to ten and fewer stays on today's race network. For longer goals this one plays the whole game, from the first piece to the last, so there's no change-over inside a game. It is [`long-value`](../README.md#the-10000-piece-player) with two outputs for the pieces still needed. **Tested and final, 29 December.** [Results](../../RESULTS.md#co-op-to-a-hundred-tetrises-ready-to-port-and-nearly-every-strong-game-finishes).

| File | What it is |
|---|---|
| `coop-value.packed` | The network in the app's packed form, 105,640 bytes, 46,365 to download by Brotli |
| `coop-value.weights` | The same before packing, 32-bit |
| `needs.json` | The constants by Tetrises to go, 1 to 100: about 480 bytes to download |
| `boards.json` | 22 boards with 1 to 100 to go and what each file says of them, and the pieces an empty board needs |
| `examples-luck.csv` | 109 deals at levels from -20 to +20, goals 12 to 100, with their exact answers by the packed file |
| `needs.f64`, `boards.py` | The same table for [`src/coopfar.c`](../../src/coopfar.c), and what wrote the boards |

## Running it

- **Shape:** `nes-value`'s, with four outputs. The packed file is laid out as the other packed networks, with four outputs in a row at the end.
- **It isn't told the Tetrises to go,** nor anything else. Its 15 clock inputs have weights of exactly 0, so it runs as the endless player does.
- **Outputs:** `q`, points to come in thousands; `r`, the log of the risk; `a` and `b`, for the pieces still needed.

**To choose a move:** `V = (1000 q - 772,496 x exp(min(r, 0))) / 1200`, in Tetrises. Each later piece counts 0.997 and a Tetris made counts 1. A board that has topped out is worth `(24,104.81 - 772,496) / 1200 = -623.7`. These are `long-value`'s numbers. Value each board and its mirror image and take the larger V. The best three landings are looked at a piece further, a landing that tops out is never taken while another lives, and the last Tetris is always taken.

**The pieces still needed,** with `n` Tetrises to go, from 1 to 100:

`pieces = constant[n] + a + b x 0.5^(n - 1)`, and never less than 1

Read `a` and `b` from the same way round that had the larger V. `n` is what's left after the landing. With none left it's 0.

| Goal, from an empty board | 11 | 15 | 20 | 25 | 30 | 50 | 75 | 100 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Pieces it says | 175 | 236 | 312 | 388 | 464 | 767 | 1,146 | 1,524 |

## Checking a port

Every line of `boards.json` has the four outputs, V and the pieces for the packed file and the full one. `rows` is 20 rows from the top, 3 hex digits each, the leftmost column the highest of ten bits. The two files differ by up to 0.07 of a piece there.

## What to expect of it

- **Two strong seats finish** 100% of games to 15, 99.95% to 25, 99.9% to 50 and 99.85% to 100, in 236, 388, 770 and 1,531 pieces.
- **The count** is right on average within two pieces up to 50 to go and 0.5% beyond, for play with the search. Picking at once, without it, takes 9% more.
- **The packed file plays as well as the full one:** 999 of 1,000 games to 100 finished by both, 1.0 ± 2.5 pieces apart.

## Luck

[The rule and table for matches and co-op](../../results/luck/budget/shared/README.md), unchanged. Each seat has its own savings and pays for the pieces dealt to it.

- **A piece's worth** is less the fewest pieces still needed after any of its landings that live, over 14.5. A landing that makes the last Tetris needs 0.
- **A piece that can't live** counts as an empty board with the whole goal to make, or as the worst of the seven if that's worse.
- **`examples-luck.csv`:** `to_make` is the Tetrises still to make and `goal` the whole goal. The other columns are as in the shared examples, and `tools/pursedeal.py` gives the same answers to 12 places.

**Bad luck ends some games.** Both seats at the same level, 300 games each:

| Level | Finished to 15 | To 25 | To 50 | To 100 | Pieces to 100 |
|---|---:|---:|---:|---:|---:|
| **-5** | **95%** | **93%** | **90%** | **85%** | 3,068 |
| 0 | 100% | 100% | 100% | 100% | 1,538 |
| +2 | 99.7% | 99.7% | 99.7% | 99.7% | 1,312 |
| +5 | 100% | 100% | 100% | 100% | 1,128 |
| +10 | 100% | 100% | 100% | 100% | 1,021 |

These are strong seats. No seat is ever over its budget. On the last Tetris the odds turn to other pieces than before, though no harder, as only the piece that ends the game counts then. That's meant.
