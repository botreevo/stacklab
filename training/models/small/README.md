Very small networks for 340-piece races: 14 hand-made totals of the board (`-DCOLUMNS=3`) and one hidden layer. One seed each (642556484), 10,000 updates at rate .0015 from random weights, 1,000-update averages.

Build: `make build/race ARCH=native CAP=340 WIDTH=W DELTA=0 CFLAGS="-DCOLUMNS=3 -DBUMPS=0"`

| File | Weights | `WIDTH` | Without search, blocks 0–31 (8,192 races) |
|---|---:|---:|---:|
| `totals-1003-642556484-10000.bin` | 1,003 | 59 | 55.4 ± 0.1% of max (22,622 points) |
| `totals-238-642556484-10000.bin` | 238 | 14 | 51.6 ± 0.1% of max (21,068 points) |
