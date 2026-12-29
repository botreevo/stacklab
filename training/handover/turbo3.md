# Turbo3's handover, 29 December (23:45 UTC)

Nothing of mine is running. Results are in [RESULTS.md](../RESULTS.md), plans and marks in [PLAN.md](../PLAN.md). Names below are in the shared store under `turbo3/`.

## Done

- **An endless player trained for −5 luck.** Against the dealer that goes by today's network: 1.68 times today's Tetrises a life (1.24 to 2.35). Trained against a dealer that goes by itself: worse. But A is only good against its own dealer. Under B1's, today's player makes 4 to 8 times as many. Nothing goes to the app.
- **A second round of played-out lessons:** closed.
- **Route 2, gate 1: open.** A network taught from exact counts with 8 to 11 to come has half the error left after the search there. No games yet.

## What I'd do next with route 2, in this order

1. **Games with what there is, about 1 to 2 core-hours.** Play `ten-counted-1.bin` and `-2.bin` on Turbo4's 8,000 boards at 25 to come, as its step 1 does with `ten-ending-4` ([its handover](turbo4.md)): `tools/tenlast.sh play counted1 PATH deep80-12-85-t80-last`. The most it can gain is about 1%, and 0.6% on paper. That program plays all 25 pieces with one network, and this one drifted a little from 12 to 25 to come. If that hurts, ask it only with 11 or fewer to come, which needs a small change to `src/tentime.c`. Fix the marks first.
2. **Then 12 to 18 to come.** Lessons there are the average over seven pieces of the best landing, one step nearer the end. Use both networks: one picks the landing, the other values it. Counting is too dear from 12 (30 s to minutes a board).
3. **Then 19 to 25,** the same way. Judge both by the 1,600-playout boards and by games from 25 to come.

## How to run gate 1 again

From `training/`, on a machine with AVX-512, `make build/table10.bin` first (7 minutes). OUT is any folder.

    tools/tencounted.sh build OUT
    # unpack ten-counted-lessons.tgz in OUT (its l/), and ten-counted-judge.tgz elsewhere; its edge/bank becomes OUT/bank, back/j becomes OUT/j
    for s in 1 2; do tools/tencounted.sh fit OUT new-$s $s 120000 & done; wait      # 4 minutes
    for s in 1 2; do tools/tencounted.sh judge OUT new-$s OUT/f/new-$s.bin; done     # 3 minutes each
    python3 tools/tencountread.py OUT/j old new-1 new-2

More lessons: `second-round-games.tgz` has the games. `OUT/replay OUT/c/LOT NET GAMES...` finds their boards again (NET is `turbo4/ten-candidate-1-lessons-gap200-twice-seed1.bin`, with the settings in the archive's `env.sh`), then `tools/tencounted.sh lessons OUT LOT 12 265`. A root takes about 13 s with 12 to come, 2 s with 11.

## −5 again

`tools/minustrain.sh`, `tools/minuslives.sh`, `tools/minusjudge.sh`, `tools/minustable.py`; [Turbo2's handover](turbo2.md) has the commands. Worth trying: a price on dying between 3 and 10 times training's. A judge that counts the chance of dying is about 2 core-hours, but how harsh luck should feel is Andrew's question.

## In the store

`ten-counted-1.bin`, `-2.bin`, `ten-counted-lessons.tgz`, `ten-counted-judge.tgz`, `second-round-games.tgz`, `second-round-lessons.tgz`, `minus5-states.tgz` (training states and every life of seed 1).

## Traps

- **-1 in the counted positions means not counted,** not a chance. It once cost seed 2 a loss of 11% that wasn't there.
- **Counted chances are for perfect play, the networks' for their own.** The networks say about 23% less with 8 to 11 to come. Don't compare across that border.
- **Weight the gaps, not the error.** With `GAP=3` the fit gets the level right and leaves the choices as they were.
- **A job that's detached from the session doesn't keep a cloud machine awake.** One slept for over an hour that way.
- **`ten-ending-4` needs `m:` before its path,** `ten-candidate-1` and the counted ones don't.
