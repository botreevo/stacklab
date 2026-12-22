# Which columns Tetrises are made in

Three players, each with its usual search, on ordinary random pieces (22 December 2026).

| Player | Played | Tetrises | Lines as Tetrises | Clean | Next one in the same column | Columns 1–10, % of Tetrises |
|---|---:|---:|---:|---:|---:|---|
| `demo`: the stacklab endless player (`both-rc-3e7`) | 4.0M pieces | 189,770 | 47.5% | 93.3% | 56.0% | 17.0, 3.1, 8.1, 9.2, 13.9, 19.1, 7.3, 9.8, 3.2, 9.1 |
| `tetris-only`: only Tetrises score, a life worth 500,000 (`tetris-rc-next-500000-1`) | 4.0M pieces | 161,015 | 40.3% | 99.96% | 43.9% | 2.0, 1.3, 3.7, 12.1, 29.2, 28.5, 14.9, 5.5, 1.3, 1.4 |
| `student`: 340-piece races, search price .004 | 2,048 races | 47,762 | 71.8% | 97.3% | 99.0% | 99.4 in column 1 |

- **Clean** means the Tetris cleared the bottom four rows of the board.
- **The student** keeps a well on the left edge. **The Tetris-only player** mostly wells in the middle, and usually stays put or moves to a neighbouring column. **The demo player** has no fixed well and favours neither side.
- These are one network each. Which side a network's well is on can differ by seed.

Files: `shares.csv` (Tetrises by column), `moves.csv` (given a Tetris in one column, the column of the next, with counts; chains break at a top-out or the end of a race) and `heights.csv` (rows underneath; 0 is clean). Columns count from 1 at the left.

Every Tetris was checked: taking its four rows out of the board before had to leave the board after. The one exception is a race's last piece, which has no next board. Counts and Tetris rates match the players' own, and the student's score matches its published one. Made with [tetris_columns.py](../../tools/tetris_columns.py); the logs come from `TETRISES=file both play` and `TIMES=file race`. `tetris_columns.py show FILE` prints the boards.
