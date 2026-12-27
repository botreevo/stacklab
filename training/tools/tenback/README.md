# Reading the boards made backwards

For [`src/tenback.c`](../../src/tenback.c), whose top explains `pool`, `grow`, `look` and `next`. Results are in [RESULTS.md](../../RESULTS.md#boards-made-backwards-no-route-to-a-perfect-ten-that-our-networks-miss).

Fetch `turbo6/backwards-boards.tgz` from the shared store, unpack it in a folder, and:

```sh
export BK=folder
python3 tools/tenback/read.py check   # our own boards in place of the made ones: must come out near 1
python3 tools/tenback/read.py         # the made boards against ours
python3 tools/tenback/ours.py         # the same shapes in our own games
```

- `pool3000`, `grown0`, `grown.5`, `grown1`: the boards, and `.csv` from `tenback look`. The number is the power of the network's chance that picked the steps back.
- `games*`: each played on twice by `deep80-12` without `FLOOR` (`tentime` with `FROM`, `EACH=2`, `SEED=94000000`).
- `own.claims`, `own.more`: every board of `deep80-12`'s 40,000 games from 56,000,000, by [`src/tenreplay.c`](../../src/tenreplay.c). `prep.py` drew `ownmatch`, `ownnext` and `own10` from them. It also needs `own.boards`, 108 MB, which isn't in the archive: make it again with `tenreplay` from `turbo6/ten-deep80-12-56m.tgz`.
