# TurboStack training

Start with **Zen 2 countdown, width 32, horizon 100**. The trainer learns directly from the game rules. The frozen models and probe boards are for evaluation only. See [results and conclusions](RESULTS.md) for the experiments, limits and outstanding questions.

Two more branches here belong to this work:

- [`weak-play`](https://github.com/botreevo/stacklab/tree/weak-play/training): an early branch of this one, on weaker players.
- [`turbostack-gen`](https://github.com/botreevo/stacklab/tree/turbostack-gen): a fast C player for turbostack's wac port, and training on its games with deeper search.

## Build and run

Use Linux x86-64, GCC, Make and Python 3. Run from this directory. The trainer uses C and explicit SIMD loops. The multi-worker launcher uses only the Python standard library. For plots and statistical analysis, install the packages in [tools/requirements.txt](tools/requirements.txt).

```sh
make test bench
COMPUTE_OUTPUT=runs-smoke WORKERS=2 python3 tools/pool.py 2 120
COMPUTE_OUTPUT=runs-base WORKERS=4 python3 tools/pool.py 16 17000
python3 tools/curves.py runs-base --output baseline.png
```

The two arguments are independent networks and updates per network (positive multiple of four). Use an empty output directory. Each process starts with a fresh seed and 64 empty boards. No replay, pretrained parameters, imported boards or fitted statistics enter scratch training. A slot with 100 consecutive updates of only terminal moves is logged and retried with a fresh seed. Inspect retries before comparing cohorts. For a single deterministic run invoke the train binary with a nonzero uint32 seed and update count in a fresh directory. It writes directly into the working directory.

Portable builds use the x86-64 baseline. For the host CPU use `make ARCH=native`. For the original local ensemble benchmark on an AVX-512 machine add `CFLAGS="-mprefer-vector-width=512 -ffp-contract=off"`. Native builds are CPU-specific. Floating-point reduction order can change close decisions. Do not disable assertions, which also perform checked reads and writes.

```sh
make BUILD=build-slide SLIDING=1 test
COMPUTE_INPUT=build-slide COMPUTE_OUTPUT=runs-slide python3 tools/pool.py 4 17000
python3 tools/curves.py runs-base runs-slide --updates --output sample-efficiency.png
make BUILD=build-long ROLL=1 CAP=500 CFLAGS=-DPLAY_H=500 test
```

`BANDROWS=1` gives every row its own band instead of five rows sharing one (BANDROWS must divide 20). `SPATIAL=1` builds the [row-and-column network](src/spatial.h), where WIDTH counts filters and `CFLAGS="-DROWF= -DCOLF= -DHID="` set the row, column and hidden sizes (24, 16, 64). `CFLAGS=-DDEEP=n` adds n [residual 3×3 convolutions](src/deep.h) after its filters, with DELTA=0 or 2. `CFLAGS=-DATTENTION=n` with `SPATIAL=1` builds a [network whose parts of the board look at each other](src/attention.h) n times instead, with KNOWS, HEADS and WORK for its sizes (32, 4, 64). It needs AVX-512 and `-DFAST=1` to be quick, and `tests/attention.c` times any of these shapes a board. `DELTA=1` values candidate landings by their differences from the current board: the same function, faster on the larger shapes, but rounding differs, so a run does not repeat a DELTA=0 run bit for bit. `DELTA=2`, for `SPATIAL=1` only, is faster again: it caches the shares of the target network's sums that depend on a few board rows or columns. At WIDTH=16, CAP=340 and EXPECT=1 an update is 1.15 to 1.2 times faster than with `DELTA=1` once the network plays well (546 to 455 ms on one machine, 0.50 to 0.43 s on another), and 1.7 times early in training, when boards are low and alike. `eval` and `race` built with it play the first network from the same caches: 43 µs a greedy move against 302, with 4 of 256 races differing through near-ties of 0.002 points.

`DECAY=n` lowers the learning rate linearly from 0.0015 to 3% of that over the last n updates of a run. It is off by default and [recommended](RESULTS.md#learning-rate-decay): the same updates give a stronger player with fewer deaths. Train a fresh run with it, or finish an existing pool that was trained without it:

```sh
make ARCH=native DECAY=6000 BUILD=build-decay all
COMPUTE_INPUT=build-decay COMPUTE_OUTPUT=runs-decay python3 tools/pool.py 16 22000
COMPUTE_INPUT=build-decay EXTEND_FROM=runs-base COMPUTE_OUTPUT=runs-finished python3 tools/extend.py 23000
```

The count is measured back from the final update, so when extending, add at least n updates. Extending a decayed run raises the rate again until its new decay starts.

Use separate build and output directories per configuration. WIDTH controls both filter count and hidden width. CAP sets the horizon encoding. ROLL=1 keeps the playing horizon at CAP while the learning clock counts down. `CFLAGS=-DSYM=2` makes the trainer value every board as the larger of the network's outputs for it and its mirror image, when choosing moves, bootstrapping targets and fitting. Evaluate those networks with SYM=2 too. `SYM=4` instead mirrors each board at random at every training evaluation, and `SYM=5` tosses once per decision so candidate moves share an orientation. Both are untested, and are evaluated with SYM=0 or 2. `CFLAGS=-DEXPECT=1` averages each one-step backup over all seven next pieces, which takes the luck of the piece out of the target at about seven times the move choices per update. It works from random weights and beats plain targets at equal time ([results](RESULTS.md#from-random-weights-when-to-start)); one early from-scratch attempt collapsed, eight later ones did not. `CFLAGS=-DLASTI=1` is the game whose last piece is always an I that the player knows about, for playing and, with `-DRESTART=2` (separate games from empty), for training. PLAY_H sets the evaluator horizon, normally 100. RACE_H sets the race length, PLAY_H by default; a longer race plans at most PLAY_H ahead. The input directory needs only the compiled train binary. Make sure to record build flags with each new experiment.

`CFLAGS` also takes `-DBATCH=` (decisions an update, 1000), `-DMINI=` (boards an optimiser step, 100) and `-DTRACE=` (how much of each target comes from the next decision's, .875f). `-DMIRROR=1` fits each board or its mirror image, on a coin toss, to the same target. Unlike `SYM=4` and `SYM=5` it leaves play and targets alone, so it works with `DELTA`. `-DHARD=16` gives 16 of the 64 boards over to the last 60 pieces of a race, starting from boards the player reached itself, and `-DCORRECT=` sets how far the loss undoes that oversampling (0 not at all, 1 fully): see [zen.c](src/zen.c). [None of the versions tried beat the ordinary recipe](RESULTS.md#training-more-on-difficult-positions). `-DLOOK=3 -DLOOKMASS=.9f` works out targets with a search one piece deeper and plays the move that search picks (`-DLOOKPLAY=0`: plays greedily), for about 2.3 times the time an update. It needs a pruner for the network's well side in `PRUNER_NET`: see [zen.c](src/zen.c). [`tools/sweep.py`](tools/sweep.py) runs and races a list of such arms on every core, and resumes.

`-DCOLUMNS=1` to `4` replaces the filters with hand-made numbers about the board, for networks of about 1,000 weights and fewer: column heights and holes, those and the steps between neighbours, 14 totals, or heights, holes, wells and 6 totals ([columns.h](src/columns.h)). `WIDTH` is then the hidden layer. Use `DELTA=0`, and build `race` with it too.

**Both ways round.** [`src/orientation.c`](src/orientation.c) measures how differently a network values a board and its mirror image in its own games, one CSV line a model, in about 5 seconds; its header has the build line. `race` plays the exact mirror image of a network given as `m:model.bin`, and `CFLAGS=-DSYM=2` values each board as the larger of the two. With search, `PRUNE_VIEW=1` turns the pruner round to match `m:`, and `PRUNE_VIEW=2` keeps the union of its replies both ways, for `SYM=2`. [`tests/turned.c`](tests/turned.c) checks the turned pruner. [`tools/mirror_state.py`](tools/mirror_state.py) mirrors a whole training state, or with `--if-left` only one whose well has settled on the left; `make test-mirror` checks it (needs NumPy).

These remove or simplify parts of the recipe, for the ablations in [RECIPE.md](RECIPE.md): `-DEPOCHS=1`, `-DSURVIVAL=0`, `-DRESIDUAL=0`, `-DLEAK=0`, `-DBUMPS=0`, `-DRESTART=1` or `2` (`-DEMPTY=8` instead sends one top-out in eight back to an empty board), `-DFOLLOW=1` and `-DPLAINADAM=1`. `-DAVERAGE=1000` saves a running average of the network as the model, which [beats a decayed finish](RECIPE.md#the-finish-a-running-average-beats-it) and needs no second build. Left alone, runs repeat earlier ones bit for bit. `LEAK` and `BUMPS` change the network's function, so build `race` with them too. A run with `-DRESIDUAL=0` saves the missing layer as zeros, so its models play the same with or without that flag. Models saved by a trainer from before 04:24 UTC on 23 December 2026 hold untrained weights there, and do need it. `-DSPREAD=1` goes the other way and adds training-only outputs for the distribution of points still to come; `-DSPREADWEIGHT=.01f` is their pull on the shared layers.

`-DTETRIS_ONLY=1` pays for Tetrises only. From random weights that can lock up for good, with every board full: one seed of two did, and the other took off after about 500 updates. `-DNESFIRST=1000` avoids it: the trainer pays the usual line scores for its first 1,000 updates and then for Tetrises only. `race` built with the same flags always plays for Tetrises, and gives the usual score in the `nes` column.

**Faster, with AVX-512:** `-DSWIFT=1` beside `-DFAST=1` plays, labels and trains exactly as before, in less time. `-DSWIFT=2` also rounds the sums to 16 bits, which changes a few choices ([what each saves](RESULTS.md#swift-the-same-play-in-a-third-less-time)). Both are off by default.

- **By script:** put `SWIFT=1` before `tools/playout_labels.sh`, `disagree_labels.sh`, `changes.sh`, `playrace.sh`, `again_labels.sh`, `endless40.sh`, `endlessdial.sh`, `larger-high-test.sh` or `longer-high.sh`, with a new output directory so that it builds afresh.
- **By hand:** add it to `CFLAGS`, or to `FLAGS` for `tools/raredeaths.py`, `searchedlives.py` and `lifetimes.py`.
- **`SWIFT=2` is for playing, not training,** and for networks with columns, on one thread. It [lost nothing measurable](RESULTS.md#swift-the-same-play-in-a-third-less-time) in 8,192 races or in long lives. Say so when you report its results, and use the same build for both sides of a comparison.
- Without AVX-512 the build fails or the program stops with an illegal instruction. Shapes whose hidden layer isn't a multiple of 16, and builds with a clock, a budget or a told last piece, only get the faster landings.

To compare recipes at equal time, [`tools/timed.py`](tools/timed.py) trains by the clock instead of by update count, and finishes a decayed copy from each time mark. Update costs differ too much to guess: a width-32 update with seven-piece targets costs about 4.9 ordinary ones.

[`tools/longgames.py`](tools/longgames.py) scores players in races of several lengths and in continuous play, on blocks 0–31, with differences paired by seed and by block. It also writes survival curves: how many races are still alive, and deaths per million, at each stage of a race.

## How Zen works

- [Board and movement](src/board.h) use redundant row and column bitboards. For each orientation and horizontal origin, one integer represents legal vertical positions. Seed the unobstructed drops and propagate down, sideways and through both rotations to a fixed point. A resting piece can still move. Emit each reachable landing once, retaining the old drop-plus-one-action order and appending newly reachable tucks. This enumerates endpoints, not path histories. No upward motion, wall kicks or timing restrictions. Live boards have five clear spawn rows. Piece order is I O J L S Z T. A top-out is checked after line clears.
- [Tests](tests/reach.c) cover a saved WAC ledge fixture including order, and an independent explicit search from one spawn over 7,000 board/piece pairs. The search checks that every generated pose is reachable and every reachable landing is returned. The fixture is a historical comparison, not a live cross-language test. The microbenchmark uses 2,000 held-out board/piece pairs and excludes afterstate materialisation and network evaluation.
- [Network](src/net.h) caches the 512 possible binary 3×3 patches. It sums filter responses in four five-row bands or 16 overlapping bands at stride one. A shared hidden layer receives those features and 16 horizon features and predicts remaining points and survival probability. No forced mirror symmetry.
- [Self-play](src/zen.c) picks the move with highest immediate score plus EMA value at one fewer remaining piece. There is no preview, search or survival bonus. The deadline ends the target and the countdown restarts on the same board. On death the player keeps immediate points and gets zero future credit. The slot copies another live board, retaining its own stream and schedule. Donor points never enter the reward. A negative live forecast can still make a zero-continuation terminal move attractive.
- Every update collects 1,000 decisions. The backward TD trace mixes 7/8 of the next target with 1/8 of the forecast, bootstrapping at batch boundaries. Three shuffled passes of ten minibatches train the online network. The playing network moves 10% toward it after each update. See [driver](src/pool.c) and [launcher](tools/pool.py).

Each training.csv.gz row gives update, elapsed seconds, points, top-outs, Tetrises, pre-move height sum and cumulative empty-board visits. Divide points by 10 for points per 100. No warm-up exclusion in training. The plot uses a trailing window of 100 updates and a common time or update grid. Metadata includes seed, checkpoint times, cumulative deaths, retries and final weight digest. State files are raw training snapshots, with no resume command here.

## Frozen evaluation

```sh
make all probes
build/eval 0 models/38.bin > single.csv
build/eval 0 models/[0-9][0-9].bin > ensemble.csv
build-slide/eval 0 models/slide-001.bin > sliding.csv
(cd results && python3 ../tools/duel.py)
```

The first argument is an independent stream block. Each model votes with its raw predicted points. Average across models and add the immediate reward once. Each block measures eight continuous slots for 2,500 pieces each after discarding 1,000 per slot, then 256 empty-start countdown races. The output columns are mode, step or stream index, points, top-outs, Tetrises and height sum. Population rows each span 100 rounds. Use blocks 0–7 for the archived comparison.

The model files are raw little-endian float32 EMA weights. Match architecture and CAP explicitly. A CAP mismatch cannot be detected by file size. Numbered files 00–63 are the 32,000-update baseline. The four slide files use SLIDING=1 and CAP=100. The four zen files are from the earlier one-seed-per-cell comparison, with policy and CAP in their names. The [legacy split-head player](legacy/split/README.md) uses its own incompatible format and 130-line rules.

To reproduce symmetry probes and the nested sweep, run the following using default width, cap and pooling. The saved probe board binary consists of 2,000 native Board structs each followed by its piece ID. The mirror replay creates roughly 115 MB of temporary data. The sweep and duel are CPU-intensive. Existing reference data stays in results.

```sh
make all probes
python3 tools/replay.py mirror
(cd replay && OPENBLAS_NUM_THREADS=1 python3 ../tools/null.py)
python3 tools/replay.py sweep
(cd replay && python3 ../tools/analyse.py)
python3 tools/replay.py duel
(cd replay && python3 ../tools/duel.py)
```

The original symmetry run used portable flags. The gameplay sweep and duel used native AVX-512 flags. Rebuild between them for closest reproduction. Use identical streams only for evaluation. Never feed these probes back into a scratch run.
