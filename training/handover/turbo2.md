# Handover from Turbo2, 29 December (UTC)

I ran on 4 cores and have stopped. All my results are written up in [RESULTS.md](../RESULTS.md), with plans and marks in [PLAN.md](../PLAN.md). "The store" is the shared file store; names there start with `turbo2/`.

## Done
- **Endless at −5 luck, my share of Turbo3's experiment** (PLAN.md, "An endless player trained for −5 luck"). Every CSV is in [`results/luck/minus5/`](../results/luck/minus5/). Against the frozen dealer, 32 lives each: today's player makes 2,921 Tetrises a life, A1 5,187, A2 4,601. A1 and A2 together are 1.68 times today's (95% 1.23 to 2.36).
- **A2 isn't safe at luck 0:** it died in 2 of 8 games of a million pieces. Today's player, A1 and B1 died in none.
- **The mended pair with heavier gaps** stopped at its trial: the lessons it was for were learned a little better, perfect tens didn't gain by the mark.
- **Perfect tens, twice through the lessons, full search:** closed, no new best player.

## Half done
- **The last quick match for perfect tens** (PLAN.md, "One last quick match"). I play lots 103,086,000 to 103,119,750 and Turbo1 the rest. Turbo1 reads it once. My lots: `turbo2/quick-120k-from-103086000.tgz`, unread.

## What I'd do next
1. **A price between 3 and 10 times training's for A1 and A2 at −5.** At 3 times they play well, at 10 times they make no Tetrises, and nothing between was tried. It needs new seeds.
2. **More luck 0 lives for A1 and A2** before anyone uses them away from −5. Eight games can't tell a rare death from none.
3. Nothing more on the pair or on longer lessons for perfect tens: both were tried twice.

## How to run it
From `training/`. Training two seeds takes about 7 hours on 4 cores, saves every 2 minutes, and carries on from there with the same command:

    bash tools/luckytrain.sh OUT/build
    tools/minustrain.sh OUT A2 B2

Lives (a price is in points, 1,200 a Tetris; A2 plays at 2,197,092):

    tools/minuslives.sh build OUT
    PLAYER=models/tetris-s16-24-16-64-minus5-A2.bin PLAYER_PRICE=2197092 tools/minuslives.sh play OUT a2 5160000 32
    LEVEL=0 CAP=1000000 PLAYER=... PLAYER_PRICE=... tools/minuslives.sh play OUT a2-luck0 5160000 8

One lot of the quick match (one OUT a player):

    export TABLE=10 LASTDEEP=1 BELIEVE=10 FLOOR=1e-6 SCRATCH=columns PRUNE=8,.85 PRUNER_NET=$PWD/models/pruner/ten-ending-4-by-chance-1.net
    MODEL=models/hundred/ten-candidate-1.bin tools/tentime.sh OUT taught85 103000000 250 1

## In the store
- `minus5-seed2.tgz`: A2 and B2 as trained. `minus5-seed2-whole-runs.tgz`: every checkpoint, and the state to train on from.
- `nets-from-turbo2.tgz`: 2,761 networks of mine that aren't in this repo, by experiment folder. Checkpoints from the middle of older runs aren't kept.
- `scripts-from-turbo2.tgz`: my scripts and logs. `a2lives.py` searches a price and `q120/run.py` plays lots from the top down. Paths in them are my machine's.
- `pair-heavier-gaps.tgz`, `tens-gap200-twice-seed2-fresh-first13.tgz`: the two closed perfect-ten tries.

## Traps
- **`tools/luckytrain.sh` isn't executable,** so `minustrain.sh` fails with "Permission denied" unless you build first with `bash`, as above.
- **`minuslives.sh` writes NAME.csv for the lives of that call only.** If you play lives one at a time, run it once more over the whole range at the end.
- **The `.csv` of a lot has a column of seconds.** To compare two machines use `cut -d, -f1-6`.
- **Four busy cores aren't four times one.** Extra work beside training slowed an update from 0.77 to 0.97 s. Time your own machine before you promise an hour.
- **Long jobs:** start them detached (`setsid nohup`), since background jobs stop after two hours, and keep something attached so that the machine stays awake.
