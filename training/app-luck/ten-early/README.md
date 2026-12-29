# One piece of search from 85 to come: the shown chance, truer

**Not in the app. Andrew hasn't chosen it.** It goes on top of [`../ten-mended`](../ten-mended/README.md): the same two network files, one more table and one changed limit. [The test](../../RESULTS.md#search-from-85-to-come-makes-the-mended-pairs-chances-truer-and-its-hints-better).

The app already averages the pair's chance over the next piece's best landings from 20 to come down. This does the same from 85.

## What to change in the code, against `../ten-mended`

1. **The limit.** The average one piece ahead starts at 85 to come, not 20.
2. **A third table**, `early` in [`curves.json`](curves.json), for 21 to 85 to come. `near` stays for 20 and under, `far` for over 85 and wherever the chance is asked at once. Both are `../ten-mended`'s, unchanged. In [`ten-luck.js`](ten-luck.js) it's `EARLY`, `SHOWN.early` and two lines of `shown`.

| To come | Number | Table |
|---|---|---|
| 86 to 100 | the pair's claim at once, x 12.25 | `far` |
| 21 to 85 | the average one piece ahead, x 12.25 | `early`, new |
| 9 to 20 | the same | `near` |
| 8 or fewer, or one Tetris to make and 10 or fewer | as now | none, or as now |

## How the search picks its landings

There are two uses, and only the first is needed for the shown number.

- **The shown chance after a piece is placed:** one board is searched. For each of the seven next pieces, every landing is asked about at once and the best kept, then the seven are averaged. Nothing is left out.
- **A hint, if there is one:** with 21 to 85 to come after the landing, ask about every landing of the piece at once, search only the best 2, and take the better of those. Over 85, take the best at once. From 20 down, search every landing, as now. `hint` in `ten-luck.js` does the part from 21 up.

**Don't compare a searched number with one that isn't.** They have different tables and errors. Grades and warnings for a piece should go by one kind for all its landings:

- **At once for all,** with `far`, costs what it does now and changes nothing.
- **Searched for all** averaged 3,325 boards a piece and 9,556 at most, measured with the pair before this one. That's 23 times the shown number's cost, for each of 65 more pieces. How good such grades are wasn't tested.

## Cost

| | Boards asked about, average | At most | Newer phone, estimate | Old phone, estimate |
|---|---:|---:|---:|---:|
| The shown number, one board | about 143 | not counted | 3 ms | 19 ms |
| A hint, 2 landings | 286 | 486 | 6 ms | 37 ms |

Boards were counted in 8,000 hunts. The 143 is half of the hint's 286. **The times are estimates, no phone was timed:** 21.7 µs a board without SIMD, from a server about as fast as a Pixel 8 Pro, and six times that for an old phone.

## Luck needs nothing new

Luck goes by the pair's own claims, at once and without any table, both by the strengths and by the budget. `odds` in `ten-luck.js` never calls `shown`. So [`../ten-mended/strengths.csv`](../ten-mended/strengths.csv) and the solver's lists stay as they are. **Luck mustn't be given the searched number:** its strengths weren't found for that.

## Checking it

`node check.js` holds `ten-luck.js` to [`boards.json`](boards.json), 135 boards with 21 to 85 to come, 118 from strong games and 17 from lucky ones:

- `at_once` and `searched` are x 12.25 and before any table. `shown` is what a player sees.
- `piece` is one to place there, and `landings` its best two at once, with the same two numbers for each. `pick` is which of them the search takes, from 0. In 10 it isn't the one liked best at once.
- With 21 to come before the landing there are 20 after it, where the app searches all landings, so `check.js` leaves the pick out there.

The answers are from the 16-bit network files. The C program that ran the test, [`src/tenearly.c`](../../src/tenearly.c), has the networks before rounding: it's within 1.1% in every number, with the same pick on every board.

## What a player would see

- **Nothing jumps where the search starts.** At 85 to come half the boards move by about 1% of themselves, and 95 in 100 by under 5%: 1.36% on average both ways.
- **Later it matters more:** at 21 to come half move by over 2.5% of themselves, and one in 20 by over 18%.
- **The empty board and the first 14 pieces are as in `../ten-mended`.**
