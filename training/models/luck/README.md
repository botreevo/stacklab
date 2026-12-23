Forecasts of how many Tetrises a player will still make ([`src/forecast.h`](../../src/forecast.h)), for dealing it luck. Each is fitted to 120,000 of the player's own even-odds games (24 boards a game, 6 epochs; `five-pair-1-24000` to 160,000, its `slips-10` for 5 epochs). `../../results/luck/NAME-table.csv` counts the same games by length and Tetrises, except that `five-pair-1-24000` has `taught-table.csv` and its `slips-10` has `slips-table.csv`.

| Forecast | Player |
|---|---|
| `five-pair-1-24000` | `models/taught/five-pair-1-24000-avg3000.bin` |
| `…-slips-05`, `-10`, `-20` | the same with `MISTAKE=near` and `LAPSE=.05`, `.1`, `.2` |
| `weights-13342` | `results/size/xs-1103189712-16000.bin` |
| `weights-4178` | `results/size4000/rc15-100000005-steered-40000.bin` |
| `weights-1003`, `weights-238` | `models/small/totals-*`. They read the board through the hidden layers of `five-pair-1-24000-avg3000.bin`: build [`src/features.c`](../../src/features.c) in its shape as a library and set `FEATURES` to it and `FEATURES_MODEL` to those weights |
