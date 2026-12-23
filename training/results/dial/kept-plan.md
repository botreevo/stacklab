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

## Stage 1: both ways fail the gate

23 December, 07:01 UTC. [Races and luck](kept-stage1.csv). 340 pieces without search, Tetrises a race less Tetris-only 1's, luck out:

| Updates | Held | Free | Races |
|---:|---:|---:|---:|
| 0 | the same play | the same play | 64 |
| 500 | −5.91 ± .15 | −8.69 ± .16 | 512 |
| 1,000 | −4.67 ± .13 | −6.21 ± .14 | 512 |
| **1,500, the gate** | **−4.41 ± .06** | **−5.34 ± .07** | 2,048 |

Tetris-only 1 makes 22.38 ± .03 less luck. The gate was −0.10. At 1,000 pieces, playing by the dial until 340 are left, both were about 14 Tetrises behind it (plain, 1,024 races). So stage 2 doesn't start.

- **Holding the clock's targets doesn't protect the play.** Held was taught Tetris-only 1's own values and still lost 5.9 Tetrises in 500 updates.
- **The damage comes at once and then slowly heals.** That looks like a shock from the start, not a lasting clash between clock and dial. The dial's new parts begin at nothing, so their first errors are large, and they pull on the weights that both ways to play share. The rate was .0005. Tetris-only 1 was last trained at .0001. Which of these matters isn't tested.
- The runs weren't stopped early for this: the races at 500 and 1,000 updates were played after the gate, to see which way they were going.

## Stage 1b: the dial added without the shock

Fixed 23 December, before either step was raced. Approved by the coordinator.

Adam as I'd built it has no bias correction, so its first few hundred steps are up to six times the set rate when gradients agree. That made the start of stage 1 rougher still. Both steps here use the correction (`PLAINADAM=1`).

1. **Frozen.** Only the dial's inputs and the risk output are trained (`FREEZE=1`), 1,000 updates at .0005, falling over the last 500. The clock's boards now see none of the dial's inputs, so Tetris-only 1's play in the last 340 pieces can't change: `tests/clocked.c` checks that its values stay the same to the last bit after training. Then 1,000 pieces, blocks 0–3, 1,024 races, no search, against Tetris-only 1, luck out. And Tetrises a life at a Tetris rate of 60%, beside the longer-trained dials'.
2. **Freed at .0001,** the clock held to Tetris-only 1's values, 1,500 updates. 340 pieces are raced every 250 updates on blocks 0–1 (512 races), luck out. It stops if a check is more than 0.10 behind Tetris-only 1 by more than 2 standard errors. The gate at 1,500 is as before: no more than 0.10 behind, 2,048 races.

**How it will be read:**
- Step 2 passes the gate and beats step 1 at 1,000 pieces: stage 2 with that recipe.
- Step 2 fails: the frozen network is worth going on with only if it's no more than 2 standard errors behind Tetris-only 1 at 1,000 pieces. If not, the one-network idea is closed for now.

## Stage 1b: it fails too, so this is closed for now

23 December, 07:40 UTC. One seed. Tetrises a race less Tetris-only 1's, no search, luck out. [340-piece races](kept-stage1.csv) (`gentle`), [1,000-piece races](kept-longer-races.csv) (`frozen`, `gentle1500`).

| | 340 pieces | 1,000 | Topped out at 1,000 |
|---|---:|---:|---:|
| Tetris-only 1 itself | 22.4 | 65.2 | 27% |
| Step 1, frozen | the same by construction | **−15.13 ± .39** | 37% |
| Step 2, 500 updates | **−0.55 ± .07**, stopped | | |
| Step 2, 1,000 updates | −0.38 ± .05 | | |
| Step 2, 1,500 updates | −0.43 ± .05 | **−3.36 ± .23** | 30% |

Plain, step 2 at 1,500 updates is −0.39 ± .15 Tetrises and −0.94 ± .41 points of NES at 340 pieces, and −3.61 ± .44 and −2.99 ± .46 at 1,000.

- **Step 1: what Tetris-only 1 knows isn't enough for the dial.** With only the dial's own inputs and the risk output to train, it's 15 Tetrises behind at 1,000 pieces. At a Tetris rate of 60% it makes about 10 Tetrises a life (25,695 in 2,514 lives). The longer-trained dials make about 30,000 (240,098 in 8 lives).
- **Step 2: the gentler start did most of what it was for.** The loss at 340 pieces after 1,500 updates went from 4.4 Tetrises to 0.4. But 0.4 is four times what the gate allows, and it didn't shrink between 1,000 and 1,500 updates. At 1,000 pieces the network is worse than the longer-trained dial 1, which is 1.85 ± .41 behind (plain).
- Three things changed between stage 1 and step 2: the rate, Adam's correction and the frozen start. This doesn't say which one helped.
- Not tested: whether many more updates would close the gap, a larger network, or more than one seed.

**The checks didn't run as planned.** The trainer saves only on multiples of 100, so asking for every 250 updates gave every 500. The first check waited for a file that never came, and training had passed 1,400 updates before I noticed. The check at 500 fails the rule, so that is where step 2 stopped as a test. The races at 1,000 and 1,500 were played afterwards, to see where it was heading.
