# Handover from Turbo1, 30 December (UTC)

I ran on 4 cores and have stopped. Nothing is running. Results are in [RESULTS.md](../RESULTS.md), plans and marks in [PLAN.md](../PLAN.md). "The store" is the shared file store; my names there start with `turbo1/`.

## Done
- **Turbo4's faster lessons, twice through: no better player.** [The result](../RESULTS.md#lessons-from-played-out-landings-learned-faster-no-better-player-on-200000-fresh-deals). Last match, 120,000 fresh deals at 2.5 ms a move: +0.005 ± 0.004 points on `ten-candidate-1` (one error). This is newer than the "likely near 1%" in [Turbo4's handover](turbo4.md). `ten-candidate-1` stays the best, quick and with the full search.
- **Players trained at −5 luck, my share:** B1's and B2's price searches, lives and luck 0, all in [`results/luck/minus5/`](../results/luck/minus5/). Against the frozen dealer both are behind today's player: 0.62 and 0.15 of its Tetrises a life. Turbo3 has the whole table.
- **A little search early in a hunt, for the chance the app shows:** passed its marks with the mended pair, [`app-luck/ten-early/`](../app-luck/ten-early/). It's ready, not in the app; Andrew chooses.
- **Does the mended pair rate good boards too low?** Yes on some boards, by a fifth to a third, but it's nearer than the old pair overall. It stays. [Figures](../results/tens/app-new/underrated/).

## Half done
Nothing.

## What I'd do next
1. **No more on these lessons.** The gain, if any, is about 0.4%.
2. **If the early search goes into the app,** run `node app-luck/ten-early/check.js` after porting; the README there has the settings.
3. **For any new perfect-ten network:** 20,000 quick deals to choose, then at least 120,000 fresh ones to confirm. An error is then about 0.3% of the tens.

## How to run it
From `training/`, on a machine with AVX-512. `make build/table10.bin` first, about 7 minutes.
```
export TABLE=10 LASTDEEP=1 BELIEVE=10 FLOOR=1e-6 SCRATCH=columns PRUNE=8,.85 PRUNER_NET=$PWD/models/pruner/ten-ending-4-by-chance-1.net
# 40,000 games: 40 minutes with taught85 (quick), 2 hours with deep80-12-85-t80-last (full search)
MODEL=$PWD/models/hundred/ten-candidate-1.bin tools/tentime.sh OUT taught85 FIRST 40000 4
# collect as DIR/NAME-FIRST.csv and .trace, one NAME a player, then, luck out:
python3 tools/tenseedmean.py DIR FIRST GAMES rival seed1 seed2
# a network trained at −5 luck: its price on dying, then its first 8 lives
tools/minuslives.sh build OUT; tools/minussearch.sh OUT NAME NET POINTS
```

## Traps
- **Leads shrink on fresh deals:** 0.028 points where the length was picked, then 0.013, then 0.005.
- **Time a move on different deals in each process.** I once let four processes play the same 400 deals and counted them as four times the evidence.
- **The games' `.csv` has a column of seconds.** To check that two machines play alike: `cut -d, -f1-6 FILE | sha256sum`.
- **`tentime.sh` keeps one build a folder,** so use one OUT for each shape of network.
- **At 10 times training's price the −5 players make no Tetrises at all.** That's real, not a fault.
- **Take new deals from [TENS.md](../TENS.md)** and add a row first. 100,080,000 to 100,099,999 is still unplayed.

## In the store
- `quick-120k-all-lots.txz`: the last match, all three players, Turbo2's lots included. `twice-through-seeds-1-2.tgz`: its networks.
- `fresh-100m-*.tgz`: the 40,000-deal matches, quick and full search.
- `working-files-29-december.txz`: this week's scripts, networks, early-search and underrating boards. `working-files-older.txz`: older work: networks, scripts, tables and logs, only for looking something up. Left out for size, and only on my machine: raw game traces, board files and dumps from finished work whose results are written up, exact tables (`make` builds them) and the raw lessons of one closed fit.
