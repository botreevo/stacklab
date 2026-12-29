# Turbo4's handover: more perfect tens (29 December, 23:15 UTC)

**Best player:** `models/hundred/ten-candidate-1.bin` with `deep80-12-85-t80-last`, about 1.38%, 0.65 s a game. Nothing of mine beats it. Nothing is running.

## Done, 95%, share of its tens

| Question | Answer |
|---|---|
| More search, last 25 pieces | 3.7 times the time: +0.29 ± 0.27%. 19 times: +0.98 ± 0.94%. Too dear to use |
| Four times, 75 to 51 to come | +0.18 ± 0.28% |
| Four times, 50 to 26 | -0.23 ± 0.24% |
| Lessons from played-out landings, twice through | +0.012 ± 0.014 points (Turbo1's matches). Likely near 1%, not shown |
| A second round, longer lessons, "error after the search" as a yardstick | closed; the yardstick didn't rank 17 networks |

By the marks, search is finished for this network near today's time. What's left is better values.

## Half done or not started

1. **Does the cheap test work between two networks?** Not started. Marks in PLAN.md, same title: it works at ± 0.7% or less. About 1 core-hour.
2. **100 to 76 to come, four times the time.** Not needed by the marks, as neither other stretch passed. 6,000 games, about 4.7 core-hours, about ± 0.7%.
3. **A network for the last 25 pieces:** Turbo3 has the first gate. I'd do 1 before its gate 3.

## How to run them

In `training/`, on a machine with AVX-512. `make build/table10.bin` first, about 7 minutes. Unpack `turbo4/tens-one-stretch-boards-and-games.tgz` from the store there: it has all boards and parts in `runs-ten/last`. Scripts keep finished parts, so run them again after a stop; `MINUTES=100` starts no part after that.

```
# 1. ten-ending-4 on the stored 8,000 games. The m: matters
tools/tenlast.sh play ending4 m:models/hundred/ten-ending-4.bin deep80-12-85-t80-last
sort -t, -k1,1 runs-ten/last/four.* | cut -d, -f1-8 > a; sort -t, -k1,1 runs-ten/last/ending4.* | cut -d, -f1,5- > b
join -t, a b > c; python3 tools/tenlast.py candidate,ending4 c
# 2. the first 25 pieces (the boards at 100 are all empty)
tools/tenlast.sh boards 100; tools/tenlast.sh stretch st100 100 6000 s100
python3 tools/tenstretch.py runs-ten/last/st100.*
```

`python3 tools/tenlast.py spread ...` and `tenstretch.py spread ...` give errors without saying who's ahead. In 1 the gain printed is `ten-ending-4`'s over `ten-candidate-1`, so expect it below zero.

## Traps

- **`ten-ending-4` needs `m:`** (well on the left). Without it, it still plays, just far worse.
- **Delete `runs-ten/last/tool`** if `src/tenlast.c` or `src/tentime.c` changes, or on another kind of processor.
- **The exact table is hardly ever reached by search:** about 99% of what even the 19-times search ends on is the network's own value until 12 to come.
- **Practice errors were too small** by up to half: 19 times gave ± 0.94% where I expected 0.5%.
- **`STRETCHES=1` in `tensturdy.py`** takes 3% off the error on large matches, not the 14% I first said.
- **102,000,000 to 102,003,999 are used** by these boards; 46,900,000 on is practice.

## In the store, all under `turbo4/`

- `tens-one-stretch-boards-and-games.tgz`: everything above.
- `tens-29-december-working-files.tgz`: networks of the played-out lessons (`runs-ten/more`), judged boards, scripts.
- `tens-second-round-lessons.tgz`: the closed second round. `ten-played-out-lots-*.tgz`: the first round's lessons.
- `ten-candidate-1-lessons-gap200-twice-seed1.bin`, `-seed2.bin`: the two likeliest networks to be a little better.
- `tens-25-to-28-december-working-files.tgz`, `tetris340-working-files.tgz`, `endless-and-small-runs.tgz`: older work, only for looking something up.
