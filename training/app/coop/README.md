# The network for co-op to more than ten Tetrises

Co-op to ten and fewer stays on today's race network. For longer goals this one plays the whole game, from the first piece to the last, so there's no change-over inside a game. It is [`long-value`](../README.md#the-10000-piece-player) with two outputs for the pieces still needed. **Being tested: the comparison of networks, the packed file's play and luck. This page says so until they're in.**

| File | What it is |
|---|---|
| `coop-value.packed` | The network in the app's packed form, 105,640 bytes, 46,365 to download by Brotli |
| `coop-value.weights` | The same before packing, 32-bit |
| `needs.json` | The constants by Tetrises to go, 1 to 100: about 480 bytes to download |
| `boards.json` | 22 boards with 1 to 100 to go and what each file says of them, and the pieces an empty board needs |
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

Every line of `boards.json` has the four outputs, V and the pieces for the packed file and the full one. `rows` is 20 rows from the top, 3 hex digits each, the leftmost column the highest of ten bits. The two files differ by up to 0.04 of a piece there.
