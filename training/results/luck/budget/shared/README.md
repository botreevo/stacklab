# Luck from a budget, for matches and co-op

The rule and the table are [the endless game's](../endless/README.md), unchanged. Only a piece's worth is each mode's own. This says what's different, and has examples to check a port against.

| File | What it is |
|---|---|
| [`../endless/table.txt`](../endless/table.txt) | The table, 704 bytes |
| [`examples-matches.csv`](examples-matches.csv), [`examples-coop.csv`](examples-coop.csv) | 78 and 100 deals at levels from -20 to +20 with their exact answers |
| [`tools/pursedeal.py`](../../../../tools/pursedeal.py) | The rule in plain Python: `deal(table, worths, push there is, level)`. It gives every x and cost here to 13 places |
| [`check-matches.csv`](check-matches.csv), [`check-coop.csv`](check-coop.csv) | Every cell of the check: what was won, the push spent, who was over |
| [`limit.csv`](limit.csv), [`limit-jumps.txt`](limit-jumps.txt) | Rough boards: with the limit at an empty board and without, and how the odds move with the level |
| [`skips.csv`](skips.csv) | Co-op games with skipped turns |
| [`marks.txt`](marks.txt), [`replay.txt`](replay.txt) | The check read against its marks, and the deals gone over again |
| [`src/luckmatch.c`](../../../../src/luckmatch.c), [`src/luckcoop.c`](../../../../src/luckcoop.c) | What played the games. `oddsOn` in each is one whole deal, from the board on |

## Whose savings pay

- **Each seat has savings of its own.** They're empty when a game starts, and nothing carries over from an earlier game, a room's last match included.
- **When a piece is dealt to a seat,** (0.0425 x its level)² is added to that seat's savings. Then the deal is worked out with all of them, and its cost, the mean square of the seven x's, comes off. All that's settled before the piece is drawn.
- **No other seat matters.** Its level and savings play no part, in a match or in co-op.
- **In co-op** a piece is dealt to the seat whose turn begins, and that seat pays. **A skip hands the same piece on** and touches nobody's savings: the seat it was dealt to has paid, and the seat that places it neither gains nor spends. The seat after that one is dealt the next. [Tested in games with skips](../../../../RESULTS.md#skipped-pieces-in-co-op-the-seat-a-piece-was-dealt-to-pays-and-skipping-gains-nothing).
- **From the boards alone:** the board before each deal, which seat the piece was dealt to (after a skip that isn't who places it), each seat's level and, in co-op, the Tetrises still to make give every x, cost and amount saved again, by going through the game from the start.

## A piece's worth

It's the best over the piece's landings of:

- **Matches:** the Tetris the landing makes, 1 or 0, plus the Tetrises `record-value` expects in the next 100 pieces. With y its output told 100, that's x = y / 1.2, and then (x + root(x² + 0.01)) / 2, so never below 0. It isn't rounded to tenths as the match's score is. A landing that tops out has nothing to come. No landing at all is worth 0.
- **Co-op:** less the pieces still needed after the landing, over 14.5, the pieces a Tetris takes. They come from the race network's second output, for the Tetrises then still to make, at least 1. Value the board both ways round and read it from the side whose first output is higher. A landing that makes the last Tetris needs 0. **However bad a landing's forecast is, it counts,** so long as the board lives. Until 29 December none counted as worse than an empty board, and on rough boards the deal was often exactly even ([why it changed](../../../../RESULTS.md#luck-on-rough-boards-in-the-race-and-co-op-it-no-longer-goes-silent)). **A piece that can't live,** as all its landings top out or it has none, counts as an empty board with the whole goal to make, or as the worst of the seven if that's worse. Otherwise the piece that ends it would look like the best one on a bad board. If some landings of a piece live, only those count. An empty board is milder than what happens, as a full board ends a co-op game.

## A line of the examples

- `rows`: the board before the deal, 20 rows from the top, 3 hex digits each, the leftmost column the highest of ten bits.
- `to_make` (co-op): the Tetrises still to make, of a goal of 5.
- `level`: the level of the seat the piece is dealt to. `other_level` (co-op) is the partner's, there only to show it isn't used. At level 0 the deal is fair: the worths there mean nothing, and x and cost are 0.
- `push_there_is`: that seat's savings, with this piece's share added already.
- `worth0` to `worth6`, `x0` to `x6`: the pieces in the order IOJLSZT. The odds go as e^x.
- `cost`: the mean square of the x's. What's left is `push_there_is` less this.
- `cannot_live` (co-op): 1 for each of the seven pieces that can't live. The lines take in rough boards on purpose.

## The check

*Played with the limit at an empty board, which has gone since. The games without it are in `limit.csv`.*

[In full](../../../../RESULTS.md#the-endless-games-luck-table-in-matches-and-co-op-it-keeps-its-budget-and-beats-todays-rule-above-0-but-misses-two-of-six-marks), 29 December. **Four of six marks hold and two miss.**

- **Hold:** nobody's ever over budget, 162,041 deals come out the same to the last bit from the boards alone, more luck never does worse, and above 0 every player spends most of the level's push.
- **Miss:** in co-op with both seats at -2, today's rule hurts a little more for the same push. And in co-op a seat's push still moves by 3 to 7 points with a partner's level, where the mark was 5.
