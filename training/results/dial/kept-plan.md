# Tetris-only 1 with a dial added: the plan

Fixed 23 December 2026, 06:42 UTC, as stage 1 began to train and before any trained network was raced. Approved by the coordinator.

**Can the best short-race network learn what the dial knows, and keep what it has?** [A dial trained longer](fused-plan.md) plays every length well but trails [Tetris-only 1](../../models/taught/tetris-only-1-24000-avg3000.bin). Without search, blocks 0–3, 1,024 paired races, plain Tetrises:

| | 340 pieces | 1,000 |
|---|---:|---:|
| Tetris-only 1 alone, planning 340 ahead | 22.40 ± .12 | 65.30 ± .37 |
| Longer-trained dial 1 alone, less that | −0.94 ± .14 | −1.85 ± .41 |
| The dial until 340 pieces are left, then Tetris-only 1, less that | | −0.81 ± .42 |

Handing over the finish gains 1.04 ± .15 on the dial alone. The rest of the gap is there while the end is still far off, so a clock for the finish isn't enough.

**The network** is Tetris-only 1 with its 340-piece clock kept, plus the dial's inputs (a life worth 3–60,000 Tetrises) and an output for the risk of dying (`-DCLOCKED=340 -DRACING=1`, `clocked:MODEL`). Before training it plays 340 pieces exactly as Tetris-only 1 does: 64 races were the same to the last line. `tests/clocked.c` checks the values. In longer races it plays by the dial until 340 pieces are left, then by the clock.

**Two ways,** one seed each. A third of the training boards are on the clock. A finished race is followed by an empty board half the time and by a board from ordinary dial play the other half, with no random landings.
- **Held** (`HOLD=1`): a clock board's target is what Tetris-only 1 itself makes of it.
- **Free:** clock boards learn by self-play.

**Stage 1:** 1,500 updates. **The gate:** 340 pieces without search, blocks 0–7, 2,048 races, luck out (judge: taught seed 1 without search). No more than 0.10 Tetrises behind Tetris-only 1. If both fail it stops there.

**Stage 2,** if the coordinator agrees after seeing stage 1: the better way, two seeds, 23,400 updates in all, the rate falling over the last 5,850. One seed of the longer-trained dial gets as much more training, as the control. The gate is checked again at a quarter and at half way, and a seed that fails stops.

**What counts at the end,** without search, mean of the two seeds, luck out:
1. 340 pieces: no more than 0.10 behind Tetris-only 1.
2. 1,000: not behind it by more than 2 standard errors. Ahead by more than 2 is the prize, and earns a test with search.
3. 10,000: not behind the control by more than 2 standard errors.
4. Endless at Tetris rates of 50% and 60%: Tetrises a life not below the longer-trained dial's beyond the two 95% intervals.
