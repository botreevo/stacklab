# Decisions frozen for GPU fits

Made by `training/fitted/freeze.c` in botreevo/turbostack; its header describes the TSF1 format, and `training/fitted/frozen_read.c` reads it.

| Folder | Decisions | Files (seeds) | Values from |
|---|---|---|---|
| `average/` | 10,000,000 | 1001-1020, 500,000 each | mean of the generator's and the student's networks, no search |
| `search/` | 5,000,000 | 2001-2040, 125,000 each | the student: every surviving landing one piece ahead, best 3 two ahead |
| `held-average/` | 100,000 | 3001-3004, 25,000 each | as `average/` |
| `held-search/` | 50,000 | 3101-3104, 12,500 each | as `search/`, but best 5 two ahead |

- Student: `models/student-selfplay-14596.bin`. Generator: run1-gen11900. Searches keep 3 replies with the student's medium pruner, `PRUNE=99,.8`.
- Boards: half from the valuing player's own play, half from races where 5% of its moves are random. All races have 340 pieces, start at random clocks, and drop their first 60 moves (`WARM=60`).
- Rows are in play order with 256 races side by side, so neighbours are related: shuffle across a whole file, or several, before making batches.
- No file shares races with another. Fit on `average/` and `search/`; measure only on the held-out folders.
- In small fits, starting with the easy boards for the first tenth of the steps gave +129 +- 86 points at 340 pieces, and reusing each decision about 8 times cost nothing measurable.
- `value = top - below`, in thousands of points. Entries for landings that die mean nothing.

Check the files with `sha256sum -c SHA256SUMS`.
