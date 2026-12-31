CC = gcc
ARCH ?= x86-64
WIDTH ?= 32
CAP ?= 100
ROLL ?= 0
SLIDING ?= 0
DECAY ?= 0
# Network shape: BANDROWS rows per band, or SPATIAL=1 for the row-and-column network.
BANDROWS ?= 5
SPATIAL ?= 0
# CFLAGS=-DCOLF=0 leaves out SPATIAL=1's columns: rows only.
# CFLAGS=-DDEEP=n adds n residual 3x3 convolutions to SPATIAL=1 (src/deep.h).
# DELTA=1 values candidates incrementally: faster, same function, different rounding.
# DELTA=2 (SPATIAL=1 only) caches parts of the target network's sums: faster still.
DELTA ?= 0
BUILD ?= build
FLAGS = -std=gnu11 -O3 -march=$(ARCH) -fopenmp-simd -Isrc -DWIDTH=$(WIDTH) -DCAP=$(CAP) -DROLL=$(ROLL) -DSLIDING=$(SLIDING) -DDECAY=$(DECAY) -DBANDROWS=$(BANDROWS) -DSPATIAL=$(SPATIAL) -DDELTA=$(DELTA) $(CFLAGS)
.PHONY: all test clean FORCE
all: $(BUILD)/train $(BUILD)/eval
$(BUILD):
	mkdir -p $@
$(BUILD)/train: src/pool.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@
$(BUILD)/eval: src/eval.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@
test: all
	$(CC) $(FLAGS) tests/reach.c -lm -o $(BUILD)/reach
	$(BUILD)/reach
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DDELTA=%,$(FLAGS)) -USYM -DWIDTH=16 -DCAP=130 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -UEXPECT -DEXPECT=1 -DLINESLEFT=1 tests/lines.c -lm -o $(BUILD)/test-lines
	$(BUILD)/test-lines
	if grep -q avx512f /proc/cpuinfo; then $(CC) $(filter-out -DCENTRED=% -DTEN=%,$(FLAGS)) -march=native tests/swift.c -lm -o $(BUILD)/test-swift && $(BUILD)/test-swift && $(CC) $(filter-out -DCENTRED=% -DTEN=%,$(FLAGS)) -DTEN=1 -march=native tests/swift.c -lm -o $(BUILD)/test-swift-ten && $(BUILD)/test-swift-ten; fi
	$(CC) $(FLAGS) tests/designs.c -lm -o $(BUILD)/test-designs
	$(BUILD)/test-designs
	$(CC) $(FLAGS) tests/training.c -lm -o $(BUILD)/test-train
	$(BUILD)/test-train
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DDELTA=%,$(FLAGS)) -USYM -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -UEXPECT -DEXPECT=1 -UHARD -DHARD=16 -UCORRECT -DCORRECT=1 tests/hard.c -lm -o $(BUILD)/test-hard
	$(BUILD)/test-hard
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DDELTA=%,$(FLAGS)) -USYM -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -UEXPECT -DEXPECT=1 -UHARD -UBATCH -DBATCH=200 -ULOOK -DLOOK=99 -ULOOKGAP -DLOOKGAP=1e9f -ULOOKMASS -DLOOKMASS=2 tests/look.c -lm -o $(BUILD)/test-look
	$(BUILD)/test-look
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DDELTA=%,$(FLAGS)) -USYM -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -UEXPECT -DEXPECT=1 -UHARD -UBATCH -DBATCH=200 -ULOOK -DLOOK=99 -ULOOKGAP -DLOOKGAP=1e9f -ULOOKMASS -DLOOKMASS=2 -DLOOKDEEPER=1 tests/look.c -lm -o $(BUILD)/test-look-deeper
	$(BUILD)/test-look-deeper
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DDELTA=%,$(FLAGS)) -USYM -UMIRROR -UHARD -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -UEXPECT -DEXPECT=1 -DSPREAD=1 -DSPREADWEIGHT=.1f tests/spread.c -lm -o $(BUILD)/test-spread
	$(BUILD)/test-spread
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DDELTA=%,$(FLAGS)) -USYM -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -UEXPECT -DEXPECT=1 -UHARD -UCENTRED -DCENTRED=1 tests/centred.c -lm -o $(BUILD)/test-centred
	$(BUILD)/test-centred
	$(CC) $(FLAGS) -UDELTA tests/gradient.c -lm -o $(BUILD)/test-gradient
	$(BUILD)/test-gradient
	$(CC) $(FLAGS) -UDELTA -USPATIAL -DSPATIAL=1 -USYM tests/cached.c -lm -o $(BUILD)/test-cached
	$(BUILD)/test-cached
	$(CC) $(filter-out -DWIDTH=% -DSLIDING=% -DSPATIAL=% -DDELTA=%,$(FLAGS)) -USYM -UDEEP -UCOLF -DWIDTH=16 -DSLIDING=0 -DSPATIAL=1 -DCOLF=0 tests/gradient.c -lm -o $(BUILD)/test-rows
	$(BUILD)/test-rows
	$(CC) $(filter-out -DWIDTH=% -DSLIDING=% -DSPATIAL=% -DDELTA=%,$(FLAGS)) -USYM -UDEEP -UCOLF -DWIDTH=16 -DSLIDING=0 -DSPATIAL=1 -DCOLF=0 tests/cached.c -lm -o $(BUILD)/test-rows-cached
	$(BUILD)/test-rows-cached
	$(CC) $(filter-out -DWIDTH=% -DSLIDING=% -DSPATIAL=% -DDELTA=%,$(FLAGS)) -USYM -UDEEP -DWIDTH=16 -DSLIDING=0 -DSPATIAL=1 -DATTENTION=2 tests/gradient.c -lm -o $(BUILD)/test-attention-gradient
	$(BUILD)/test-attention-gradient
	if grep -q avx512f /proc/cpuinfo; then $(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DDELTA=%,$(FLAGS)) -USYM -UDEEP -UEXPECT -DEXPECT=1 -DWIDTH=16 -DCAP=1 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DTHREADS=4 -fopenmp -march=native tests/steer.c -lm -o $(BUILD)/test-steer && $(BUILD)/test-steer; fi
	if grep -q avx512f /proc/cpuinfo; then $(CC) $(filter-out -DWIDTH=% -DSLIDING=% -DSPATIAL=% -DDELTA=%,$(FLAGS)) -USYM -UDEEP -DWIDTH=16 -DSLIDING=0 -DSPATIAL=1 -DATTENTION=2 -DFAST=1 -march=native tests/attention.c -lm -o $(BUILD)/test-attention && $(BUILD)/test-attention && $(CC) $(filter-out -DWIDTH=% -DSLIDING=% -DSPATIAL=% -DDELTA=%,$(FLAGS)) -USYM -UDEEP -DWIDTH=16 -DSLIDING=0 -DSPATIAL=1 -DATTENTION=2 -DFAST=1 -march=native tests/cached.c -lm -o $(BUILD)/test-attention-cached && $(BUILD)/test-attention-cached; fi
	$(CC) $(filter-out -DWIDTH=% -DSLIDING=% -DSPATIAL=% -DDELTA=%,$(FLAGS)) -USYM -UDEEP -DWIDTH=16 -DSLIDING=0 -DSPATIAL=1 -DDEEP=1 tests/gradient.c -lm -o $(BUILD)/test-deep
	$(BUILD)/test-deep
	$(CC) $(filter-out -DWIDTH=% -DSLIDING=% -DSPATIAL=% -DDELTA=%,$(FLAGS)) -USYM -UDEEP -DWIDTH=16 -DSLIDING=0 -DSPATIAL=1 -DDEEP=2 tests/cached.c -lm -o $(BUILD)/test-deep-cached
	$(BUILD)/test-deep-cached
	$(CC) $(FLAGS) -USLIDING -DSLIDING=1 -USPATIAL -DSPATIAL=0 -UDELTA -DDELTA=0 tests/sliding.c -lm -o $(BUILD)/test-slide
	$(BUILD)/test-slide
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DBANDROWS=% -DDELTA=%,$(FLAGS)) -USYM -DSYM=0 -DWIDTH=32 -DCAP=100 -DROLL=0 -DSLIDING=0 -DSPATIAL=0 -DBANDROWS=5 -DDELTA=0 tests/depths.c -lm -o $(BUILD)/test-depths
	$(BUILD)/test-depths models/zen-countdown-100.bin
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DBANDROWS=% -DDELTA=%,$(FLAGS)) -USYM -DSYM=0 -DWIDTH=32 -DCAP=100 -DROLL=0 -DSLIDING=0 -DSPATIAL=0 -DBANDROWS=5 -DDELTA=0 tests/planned.c -lm -o $(BUILD)/test-planned
	$(BUILD)/test-planned models/zen-countdown-100.bin models/pruner/run1-medium.net
	$(CC) $(FLAGS) tests/survive.c -lm -o $(BUILD)/test-survive
	$(BUILD)/test-survive
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DDELTA=%,$(FLAGS)) -USYM -DWIDTH=16 -DCAP=100 -DCLOCK=340 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -UEXPECT -DEXPECT=1 -URESTART -DRESTART=2 -DLASTI=1 tests/lasti.c -lm -o $(BUILD)/test-lasti
	$(BUILD)/test-lasti models/taught/five-pair-1-24000-avg3000.bin
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DDELTA=%,$(FLAGS)) -USYM -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DRACE_H=100 -DLASTI=1 -DPROMISE=10 tests/promise.c -lm -o $(BUILD)/test-promise
	$(BUILD)/test-promise
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DBANDROWS=% -DDELTA=%,$(FLAGS)) -USYM -DSYM=0 -DWIDTH=32 -DCAP=1 -DROLL=0 -DSLIDING=0 -DSPATIAL=0 -DBANDROWS=5 -DDELTA=0 tests/live.c -lm -o $(BUILD)/test-live
	$(BUILD)/test-live
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DBANDROWS=% -DDELTA=%,$(FLAGS)) -USYM -DSYM=0 -DWIDTH=32 -DCAP=1 -DROLL=0 -DSLIDING=0 -DSPATIAL=0 -DBANDROWS=5 -DDELTA=0 tests/both.c -lm -o $(BUILD)/test-both
	$(BUILD)/test-both
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DBANDROWS=% -DDELTA=%,$(FLAGS)) -USYM -DSYM=0 -DWIDTH=32 -DCAP=1 -DROLL=0 -DSLIDING=0 -DSPATIAL=0 -DBANDROWS=5 -DDELTA=0 -DSTART=-10 tests/traced.c -lm -o $(BUILD)/test-traced
	$(BUILD)/test-traced
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DBANDROWS=% -DDELTA=%,$(FLAGS)) -USYM -DSYM=0 -DWIDTH=32 -DCAP=1 -DROLL=0 -DSLIDING=0 -DSPATIAL=0 -DBANDROWS=5 -DDELTA=0 tests/bothgrad.c -lm -o $(BUILD)/test-bothgrad
	$(BUILD)/test-bothgrad
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DBANDROWS=% -DDELTA=%,$(FLAGS)) -USYM -DSYM=0 -DWIDTH=16 -DCAP=1 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DBANDROWS=5 -DDELTA=2 -DSTART=-10 -DTETRIS_ONLY=1 -DLONG_CYCLE=1 -DDIAL=64 -UEXPECT -DEXPECT=1 tests/boththreads.c -lm -ldl -o $(BUILD)/test-boththreads-1
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DBANDROWS=% -DDELTA=%,$(FLAGS)) -USYM -DSYM=0 -DWIDTH=16 -DCAP=1 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DBANDROWS=5 -DDELTA=2 -DSTART=-10 -DTETRIS_ONLY=1 -DLONG_CYCLE=1 -DDIAL=64 -UEXPECT -DEXPECT=1 -UTHREADS -DTHREADS=4 -fopenmp tests/boththreads.c -lm -ldl -o $(BUILD)/test-boththreads-4
	$(BUILD)/test-boththreads-1 $(BUILD)/boththreads-1.bin
	$(BUILD)/test-boththreads-4 $(BUILD)/boththreads-4.bin
	$(BUILD)/test-boththreads-1 $(BUILD)/boththreads-1.bin $(BUILD)/boththreads-4.bin
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DBANDROWS=% -DDELTA=%,$(FLAGS)) -USYM -DSYM=0 -DWIDTH=59 -UCOLUMNS -DCOLUMNS=3 -DBUMPS=0 -DCAP=1 -DROLL=0 -DSLIDING=0 -DSPATIAL=0 -DBANDROWS=5 -DDELTA=0 tests/bothgrad.c -lm -o $(BUILD)/test-bothgrad-columns
	$(BUILD)/test-bothgrad-columns
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DBANDROWS=% -DDELTA=%,$(FLAGS)) -USYM -DSYM=0 -DWIDTH=16 -DCAP=1 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DBANDROWS=5 -DDELTA=2 tests/live.c -lm -o $(BUILD)/test-live-rc
	$(BUILD)/test-live-rc
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DBANDROWS=% -DDELTA=%,$(FLAGS)) -USYM -DSYM=0 -DWIDTH=16 -DCAP=1 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DBANDROWS=5 -DDELTA=2 tests/both.c -lm -o $(BUILD)/test-both-rc
	$(BUILD)/test-both-rc
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DBANDROWS=% -DDELTA=%,$(FLAGS)) -USYM -DSYM=0 -DWIDTH=59 -UCOLUMNS -DCOLUMNS=3 -DBUMPS=0 -DCAP=1 -DROLL=0 -DSLIDING=0 -DSPATIAL=0 -DBANDROWS=5 -DDELTA=0 -DSTART=-10 -DTETRIS_ONLY=1 -DBUDGETS=25 tests/budget.c -lm -ldl -o $(BUILD)/test-budget-columns
	$(BUILD)/test-budget-columns models/tetris-c59-5000-1.bin
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DBANDROWS=% -DDELTA=%,$(FLAGS)) -USYM -DSYM=0 -DWIDTH=8 -DROWF=12 -DCOLF=8 -DHID=32 -DCAP=1 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DBANDROWS=5 -DDELTA=2 -DSTART=-10 -DTETRIS_ONLY=1 -DBUDGETS=25 tests/budget.c -lm -ldl -o $(BUILD)/test-budget
	$(BUILD)/test-budget models/tetris-s8-12-8-32-300000-1.bin
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DBANDROWS=% -DDELTA=%,$(FLAGS)) -USYM -DSYM=0 -DWIDTH=8 -DROWF=12 -DCOLF=8 -DHID=32 -DCAP=1 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DBANDROWS=5 -DDELTA=2 -DSTART=-10 -DTETRIS_ONLY=1 -DLONG_CYCLE=1 -DNES=1 -DTOLD=1 tests/told.c -lm -o $(BUILD)/test-told
	$(BUILD)/test-told models/tetris-s8-12-8-32-300000-1.bin
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DBANDROWS=% -DDELTA=%,$(FLAGS)) -USYM -DSYM=0 -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DBANDROWS=5 -DDELTA=2 tests/forecast.c -lm -o $(BUILD)/test-forecast
	$(BUILD)/test-forecast
	if command -v node > /dev/null; then node tests/luck.js; fi
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DBANDROWS=% -DDELTA=%,$(FLAGS)) -USYM -DSYM=0 -DWIDTH=16 -DCAP=1 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DBANDROWS=5 -DDELTA=2 -DSTART=-10 -DTETRIS_ONLY=1 -DLONG_CYCLE=1 -DDIAL=64 tests/dial.c -lm -o $(BUILD)/test-dial
	$(BUILD)/test-dial models/tetris-rc-mean-bank16-500000-1.bin
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DBANDROWS=% -DDELTA=%,$(FLAGS)) -USYM -DSYM=0 -DWIDTH=16 -DCAP=1 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DBANDROWS=5 -DDELTA=2 -DSTART=-10 -DLONG_CYCLE=1 -DDIAL=64 -DTETRIS_ONLY=1 -DCLOCKED=500 -DREBORN=1 -DDISCOUNT=.997 '-DDIAL_LOW=1200*3.' '-DDIAL_HIGH=1200*6e4' tests/clock.c -lm -o $(BUILD)/test-clock
	$(BUILD)/test-clock models/tetris-rc-high-dial-1.bin
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DBANDROWS=% -DDELTA=%,$(FLAGS)) -USYM -DSYM=0 -DWIDTH=16 -DCAP=1 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DBANDROWS=5 -DDELTA=2 -DSTART=-10 -DLONG_CYCLE=1 -DDIAL=64 -DTETRIS_ONLY=1 -DCLOCKED=340 -DRACING=1 -DREBORN=1 -DDISCOUNT=.997 '-DDIAL_LOW=1200*3.' '-DDIAL_HIGH=1200*6e4' tests/clocked.c -lm -o $(BUILD)/test-clocked
	$(BUILD)/test-clocked models/taught/tetris-only-1-24000-avg3000.bin
	$(CC) $(filter-out -DWIDTH=% -DSLIDING=% -DSPATIAL=% -DDELTA=%,$(FLAGS)) -USYM -UDEEP -UCOLUMNS -DWIDTH=16 -DSLIDING=0 -DSPATIAL=0 -DCOLUMNS=4 tests/gradient.c -lm -o $(BUILD)/test-columns
	$(BUILD)/test-columns
	$(CC) $(filter-out -DWIDTH=% -DSLIDING=% -DSPATIAL=% -DDELTA=%,$(FLAGS)) -USYM -UDEEP -UCOLUMNS -DWIDTH=16 -DSLIDING=0 -DSPATIAL=0 -DCOLUMNS=4 tests/columns.c -lm -o $(BUILD)/test-inputs
	$(BUILD)/test-inputs
	python3 tools/check_models.py
# A mirrored training state (needs NumPy).
.PHONY: test-mirror
TURN = $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DDELTA=% -DDECAY=%,$(FLAGS)) -USYM -UDEEP -UAVERAGE -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DDECAY=0 -UEXPECT -DEXPECT=1
test-mirror: | $(BUILD)
	$(CC) $(TURN) src/pool.c -lm -o $(BUILD)/turn1
	$(CC) $(TURN) -DAVERAGE=1000 src/pool.c -lm -o $(BUILD)/turn2
	$(CC) $(TURN) tests/mirrored.c -lm -o $(BUILD)/test-mirrored
	python3 tests/mirror_state.py $(BUILD)/turn1 $(BUILD)/turn2 $(BUILD)/test-mirrored
	$(CC) $(TURN) -UCOLF -DCOLF=0 src/pool.c -lm -o $(BUILD)/turn1
	$(CC) $(TURN) -UCOLF -DCOLF=0 -DAVERAGE=1000 src/pool.c -lm -o $(BUILD)/turn2
	$(CC) $(TURN) -UCOLF -DCOLF=0 tests/mirrored.c -lm -o $(BUILD)/test-mirrored
	python3 tests/mirror_state.py $(BUILD)/turn1 $(BUILD)/turn2 $(BUILD)/test-mirrored 16 24 0 64
	$(CC) $(TURN) -DATTENTION=2 src/pool.c -lm -o $(BUILD)/turn1
	$(CC) $(TURN) -DATTENTION=2 -DAVERAGE=1000 src/pool.c -lm -o $(BUILD)/turn2
	$(CC) $(TURN) -DATTENTION=2 tests/mirrored.c -lm -o $(BUILD)/test-mirrored
	python3 tests/mirror_state.py $(BUILD)/turn1 $(BUILD)/turn2 $(BUILD)/test-mirrored 16 24 16 64 2 32 4 64
# CFLAGS="-DEXPECT=1 -DTHREADS=4 -fopenmp" splits a row-and-column update between threads.
.PHONY: test-threads
SPLIT = $(filter-out -DWIDTH=% -DCAP=% -DSPATIAL=% -DDELTA=% -DDECAY=%,$(FLAGS)) -DWIDTH=16 -DCAP=340 -DSPATIAL=1 -DDELTA=2 -DDECAY=0 -DEXPECT=1
test-threads: | $(BUILD)
	$(CC) $(SPLIT) src/pool.c -lm -o $(BUILD)/threads1
	$(CC) $(SPLIT) -DTHREADS=4 -fopenmp src/pool.c -lm -o $(BUILD)/threads4
	python3 tests/threads.py $(BUILD)/threads1 $(BUILD)/threads4

# Perfect tens (src/ten.h). The ten-piece table is 241 MB, so it is made here, in about 7 minutes on 4 cores, and not kept in the repo.
.PHONY: test-ten
$(BUILD)/table10.bin: tools/finishall.cpp | $(BUILD)
	$(CXX) -O3 -fopenmp -march=$(ARCH) -fpermissive -w -Isrc -o $(BUILD)/finishall $<
	$(BUILD)/finishall 10 1 $@
test-ten: $(BUILD)/table10.bin
	$(CC) $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DDELTA=%,$(FLAGS)) -USYM -DWIDTH=16 -DCAP=340 -DRACE_H=100 -DPLAY_H=340 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DTEN=1 tests/ten.c -lm -o $(BUILD)/test-ten
	TEN_TABLE=$(BUILD)/table10.bin $(BUILD)/test-ten

# Players for n or more Tetrises in 100 pieces (src/goals.c), with even odds and with the last piece a known I.
GOALS = $(filter-out -DWIDTH=% -DCAP=% -DROLL=% -DSLIDING=% -DSPATIAL=% -DDELTA=% -DDECAY=%,$(FLAGS)) -USYM -DWIDTH=16 -DCAP=100 -DCLOCK=340 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DSPREAD=1 -DTETRIS_ONLY=1
.PHONY: goals test-goals
goals: | $(BUILD)
	$(CC) $(GOALS) -DKNOWNI=0 src/goals.c -lm -o $(BUILD)/goals-even
	$(CC) $(GOALS) -DKNOWNI=1 src/goals.c -lm -o $(BUILD)/goals-known
	$(CC) $(GOALS) -DRACE_H=100 -DLASTI=0 src/hundredplay.c -lm -o $(BUILD)/hundred-even
	$(CC) $(GOALS) -DRACE_H=100 -DLASTI=1 src/hundredplay.c -lm -o $(BUILD)/hundred-known
test-goals: $(BUILD)/table10.bin
	$(CC) $(GOALS) -DKNOWNI=0 tests/goals.c -lm -o $(BUILD)/test-goals-even
	TEN_TABLE=$(BUILD)/table10.bin $(BUILD)/test-goals-even
	$(CC) $(GOALS) -DKNOWNI=1 tests/goals.c -lm -o $(BUILD)/test-goals-known
	TEN_TABLE=$(BUILD)/table10.bin $(BUILD)/test-goals-known

# What the kinder ending does to the chance of ten, on every board near the end. Takes seven minutes.
.PHONY: test-kinder
test-kinder: $(BUILD)/table10.bin
	$(CC) $(GOALS) -DKNOWNI=1 tests/kinder.c -lm -o $(BUILD)/test-kinder
	TEN_TABLE=$(BUILD)/table10.bin $(BUILD)/test-kinder
# The same as goals for a player of any skill (src/skill.c).
.PHONY: skill test-skill
skill: | $(BUILD)
	$(CC) $(GOALS) -DKNOWNI=1 -DBUDGETS=65 src/skill.c -lm -o $(BUILD)/skill
test-skill: $(BUILD)/table10.bin
	$(CC) $(GOALS) -DKNOWNI=1 -DBUDGETS=65 tests/skill.c -lm -o $(BUILD)/test-skill
	TEN_TABLE=$(BUILD)/table10.bin $(BUILD)/test-skill models/hundred/goals-known-12000-avg3000.bin

clean:
	rm -f $(BUILD)/bench $(BUILD)/mirror $(BUILD)/sweep $(BUILD)/train $(BUILD)/eval $(BUILD)/reach $(BUILD)/test-train $(BUILD)/test-slide $(BUILD)/test-gradient $(BUILD)/test-cached $(BUILD)/test-rows $(BUILD)/test-rows-cached $(BUILD)/test-deep $(BUILD)/test-deep-cached $(BUILD)/test-depths $(BUILD)/test-planned $(BUILD)/test-depths-generator

probes: $(BUILD)/mirror $(BUILD)/sweep
$(BUILD)/mirror: src/mirror.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@
$(BUILD)/sweep: src/eval.c FORCE | $(BUILD)
	$(CC) $(FLAGS) -DSWEEP=1 $< -lm -o $@

# Trained to survive and nothing else. It has no clock: make CAP=1 $(BUILD)/live
$(BUILD)/live: src/live.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@

# Why survivors die, and where their risky boards come from. Needs CFLAGS with LONG_CYCLE=1 and the network's START.
$(BUILD)/doom: src/doom.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@

$(BUILD)/dangerroom: src/dangerroom.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@

$(BUILD)/doomboth: src/doomboth.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@

$(BUILD)/regions: src/regions.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -ldl -o $@

$(BUILD)/brake: src/brake.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@

$(BUILD)/both: src/both.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -ldl -o $@

# One fixed judge deals to players of any shape: see src/mode.c. KIND=0 to 3 picks the kind of player.
$(BUILD)/judge.so: src/judge.c FORCE | $(BUILD)
	$(CC) $(FLAGS) -shared -fPIC -fvisibility=hidden $< -lm -o $@
$(BUILD)/judgeboth.so: src/judgeboth.c FORCE | $(BUILD)
	$(CC) $(FLAGS) -shared -fPIC -fvisibility=hidden $< -lm -o $@
$(BUILD)/mode: src/mode.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -ldl -o $@

$(BUILD)/closecalls: src/closecalls.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@

$(BUILD)/calibrate: src/calibrate.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@

$(BUILD)/steer: src/steer.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@
$(BUILD)/selfprice: src/selfprice.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@

$(BUILD)/survive: src/survive.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@

$(BUILD)/clears: src/clears.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@

$(BUILD)/wells: src/wells.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@

.PHONY: probes bench
bench: | $(BUILD)
	$(CC) $(FLAGS) tests/bench.c -lm -o $(BUILD)/bench
	$(BUILD)/bench

# Fixed-length races. GENERATOR=<turbostack-gen checkout> plays its network instead of a Zen one.
# WITHGEN=<checkout> averages its network (GENERATOR_NET names the file) with the Zen ones given. For averages of
# n Zen networks with DELTA=2, -DCACHES=n in CFLAGS keeps a cache for each.
$(BUILD)/race: src/race.c FORCE | $(BUILD)
ifdef GENERATOR
	$(CC) $(FLAGS) -c $(GENERATOR)/value.c -o $(BUILD)/value.o
	$(CC) $(FLAGS) -DGENERATOR=1 $< $(BUILD)/value.o -lm -o $@
else ifdef WITHGEN
	$(CC) $(FLAGS) -c $(WITHGEN)/value.c -o $(BUILD)/value.o
	$(CC) $(FLAGS) -DWITHGEN=1 $< $(BUILD)/value.o -lm -o $@
else
	$(CC) $(FLAGS) $< -lm -o $@
endif

# Positions for tools/adaptive.py. ADAPTIVE=1 PRUNER=1 SEARCH=1 REPLIES=3 in CFLAGS builds a race that uses the fit.
$(BUILD)/searchrecord: src/searchrecord.c FORCE | $(BUILD)
ifdef GENERATOR
	$(CC) $(FLAGS) -c $(GENERATOR)/value.c -o $(BUILD)/value.o
	$(CC) $(FLAGS) -DGENERATOR=1 $< $(BUILD)/value.o -lm -o $@
else
	$(CC) $(FLAGS) $< -lm -o $@
endif

# The same check for the generator network: make depths GENERATOR=<checkout> NETWORK=<weights>
depths: FORCE | $(BUILD)
	$(CC) $(FLAGS) -c $(GENERATOR)/value.c -o $(BUILD)/value.o
	$(CC) $(FLAGS) -DGENERATOR=1 tests/depths.c $(BUILD)/value.o -lm -o $(BUILD)/test-depths-generator
	$(BUILD)/test-depths-generator $(NETWORK)

# Pruning network: training records, and held-out quality and speed. PRUNER=1 in CFLAGS lets race use one.
$(BUILD)/prunedata: src/prunedata.c FORCE | $(BUILD)
ifdef GENERATOR
	$(CC) $(FLAGS) -c $(GENERATOR)/value.c -o $(BUILD)/value.o
	$(CC) $(FLAGS) -DGENERATOR=1 $< $(BUILD)/value.o -lm -o $@
else
	$(CC) $(FLAGS) $< -lm -o $@
endif
$(BUILD)/trueworth: src/trueworth.c FORCE | $(BUILD)
	$(CC) $(FLAGS) -DREPLIES=3 $< -lm -o $@

$(BUILD)/prunescreen: src/prunescreen.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@

# Fit the trainer's network, in the shape and CAP given, to the mean of the generator and a 16/24/16/64 Zen network:
# make SPATIAL=1 WIDTH=24 CAP=340 CFLAGS="-DEXPECT=1 -DROWF=36 -DCOLF=24 -DHID=96" WITHGEN=<turbostack-gen checkout> distil-average
.PHONY: distil-average
distil-average: | $(BUILD)
	$(CC) $(FLAGS) -c $(WITHGEN)/value.c -o $(BUILD)/value.o
	$(CC) $(filter-out -DWIDTH=% -DDELTA=% -DROWF=% -DCOLF=% -DHID=%,$(FLAGS)) -DWIDTH=16 -DDELTA=2 -DWITHGEN=1 -c fitted/teacher_average.c -o $(BUILD)/teacher.o
	$(CC) $(filter-out -DDELTA=%,$(FLAGS)) -DDELTA=0 -DAVERAGE=1 fitted/distil_zen.c $(BUILD)/teacher.o $(BUILD)/value.o -lm -o $(BUILD)/distil-average
	$(CC) $(filter-out -DDELTA=%,$(FLAGS)) -DDELTA=0 -DAVERAGE=1 fitted/frozen.c $(BUILD)/teacher.o $(BUILD)/value.o -lm -o $(BUILD)/frozen

# Teach the combined values of several networks of one shape, with race's own code: see src/eval.c for the ways to combine them.
# make SPATIAL=1 WIDTH=16 CAP=340 CFLAGS="-DEXPECT=1" COHORT="-DSYM=2 -DCACHES=8 -DFAST=1" cohort
#   build/frozen make SEED DECISIONS "a.bin b.bin" OUT.set; build/frozen fit SEED STEPS OUT.bin OUT.set; build/start SEED OUT.bin RUN
.PHONY: cohort
cohort: | $(BUILD)
	$(CC) $(filter-out -DDELTA=%,$(FLAGS)) -DDELTA=2 $(COHORT) -c fitted/teacher_average.c -o $(BUILD)/teacher.o
	$(CC) $(filter-out -DDELTA=%,$(FLAGS)) -DDELTA=0 -DAVERAGE=1 -DCOHORT=1 fitted/frozen.c $(BUILD)/teacher.o -lm -o $(BUILD)/frozen
	$(CC) $(filter-out -DDELTA=%,$(FLAGS)) -DDELTA=0 fitted/start.c -lm -o $(BUILD)/start

# Freeze decisions for fitting, valued by the average (needs WITHGEN) or by search: see fitted/freeze.c.
# make ARCH=native SPATIAL=1 WIDTH=16 CAP=340 DELTA=2 CFLAGS=-DFAST=1 WITHGEN=<turbostack-gen checkout> freeze
.PHONY: freeze
freeze: | $(BUILD)
	$(CC) $(FLAGS) -c $(WITHGEN)/value.c -o $(BUILD)/value.o
	$(CC) $(FLAGS) -DWITHGEN=1 fitted/freeze.c $(BUILD)/value.o -lm -o $(BUILD)/freeze-average
	$(CC) $(FLAGS) -DPRUNER=1 -DSEARCH=3 -DREPLIES=3 fitted/freeze.c -lm -o $(BUILD)/freeze-search

# Fit students to turbostack-gen's network. GENERATOR=<turbostack-gen checkout>
FIT = -std=gnu11 -O3 -march=$(ARCH) -ffast-math -fno-finite-math-only -fopenmp $(CFLAGS)
.PHONY: distil
distil: | $(BUILD)
	$(CC) $(FIT) -w -c $(GENERATOR)/value.c -o $(BUILD)/value-fit.o
	$(CC) $(FIT) fitted/distil.c $(BUILD)/value-fit.o -lm -o $(BUILD)/distil
	$(CC) $(FIT) fitted/test_distil.c $(BUILD)/value-fit.o -lm -o $(BUILD)/test-distil
	for s in c3x32/bands/d32 c3x16/r24c16/d64 c4x16,c4x8/flat/d64d32 /flat/d128d64; do $(BUILD)/test-distil $$s || exit 1; done

# 130-line games and the points still to come from each position: make total GENERATOR=<turbostack-gen checkout>
$(BUILD)/total: src/total.c FORCE | $(BUILD)
	$(CC) $(FLAGS) -c $(GENERATOR)/value.c -o $(BUILD)/value.o
	$(CC) $(FLAGS) -DGENERATOR=1 $< $(BUILD)/value.o -lm -o $@

# The same records from the searching player, which plays for Tetrises or, with TETRIS_ONLY=0, for points by the NES rule:
# make $(BUILD)/total-search. PRICE=1e9 is play without search.
TETRIS_ONLY=1
GOAL=$(filter-out -DWIDTH=% -DCAP=% -DSPATIAL=% -DDELTA=%,$(FLAGS)) -DWIDTH=16 -DCAP=340 -DSPATIAL=1 -DDELTA=2
SEARCHER=-DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3
$(BUILD)/total-search: src/total.c src/searcher.c FORCE | $(BUILD)
	$(CC) $(GOAL) $(SEARCHER) -DTETRIS_ONLY=$(TETRIS_ONLY) $< -lm -o $@

# Playing for a score, and to win, in 130-line games: make goal
# With CFLAGS=-DSWIFT=2 its forecast of the rival's count must agree with a plain build's, or there's no goal: tests/goal.py
.PHONY: goal
goal: $(BUILD)/goal
$(BUILD)/goal: src/goal.c src/searcher.c FORCE | $(BUILD)
	for x in "nes 0" "rival 1" "mine 1"; do set -- $$x; $(CC) $(GOAL) $(SEARCHER) -DTETRIS_ONLY=$$2 $$(for f in Open Move Miss Win Judge Aim Roots Set Deeper Teach; do echo -DsearcherX$$f=$$1$$f; done | sed s/searcherX/searcher/) -c src/searcher.c -o $(BUILD)/searcher-$$1.o || exit 1; done
	$(CC) $(GOAL) -DTETRIS_ONLY=1 $< $(BUILD)/searcher-*.o -lm -o $@
	$(if $(filter -DSWIFT=2,$(CFLAGS)),$(CC) $(filter-out -DSWIFT=%,$(GOAL)) -DTETRIS_ONLY=1 $< $(BUILD)/searcher-*.o -lm -o $@-plain && python3 tests/goal.py $@-plain $@ || { rm -f $@; exit 1; })
# The boards at the end of a look two pieces ahead, and what the search thinks of them. Flags as for a searching race.
$(BUILD)/leaves: src/leaves.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@
$(BUILD)/leaflabels: src/leaflabels.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@
# What a searching player thinks each board is worth, by how far it looks: src/targets.c. Flags as for a searching race.
$(BUILD)/targets: src/targets.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@
# How lucky was each recorded race: src/luck.c. Build it in the judge's shape, with CFLAGS=-DRACE_H=n for races of n pieces.
$(BUILD)/luck: src/luck.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@
# Room left in playing to win: needs make goal's searchers.
.PHONY: winroom
winroom: $(BUILD)/goal
	$(CC) $(GOAL) -DTETRIS_ONLY=1 src/winroom.c $(BUILD)/searcher-*.o -lm -o $(BUILD)/winroom
# Teaching the correction for playing to win by playouts: also needs them. CFLAGS="-DFAST=1" as for the rest.
.PHONY: winfit
winfit: $(BUILD)/goal
	$(CC) $(GOAL) -DTETRIS_ONLY=1 src/winfit.c $(BUILD)/searcher-*.o -lm -o $(BUILD)/winfit
	$(CC) $(GOAL) -DTETRIS_ONLY=1 -DLEAVES=1 src/winfit.c $(BUILD)/searcher-*.o -lm -o $(BUILD)/winteach
# A few playouts during play, for the player that aims to win.
.PHONY: winplay
winplay: $(BUILD)/goal
	$(CC) $(GOAL) -DTETRIS_ONLY=1 src/winplay.c $(BUILD)/searcher-*.o -lm -o $(BUILD)/winplay
