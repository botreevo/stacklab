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
# DELTA=1 values candidates incrementally: faster, same function, different rounding.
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
	$(CC) $(FLAGS) tests/training.c -lm -o $(BUILD)/test-train
	$(BUILD)/test-train
	$(CC) $(FLAGS) -UDELTA tests/gradient.c -lm -o $(BUILD)/test-gradient
	$(BUILD)/test-gradient
	$(CC) $(FLAGS) -USLIDING -DSLIDING=1 tests/sliding.c -lm -o $(BUILD)/test-slide
	$(BUILD)/test-slide
	python3 tools/check_models.py
clean:
	rm -f $(BUILD)/bench $(BUILD)/mirror $(BUILD)/sweep $(BUILD)/train $(BUILD)/eval $(BUILD)/reach $(BUILD)/test-train $(BUILD)/test-slide $(BUILD)/test-gradient

probes: $(BUILD)/mirror $(BUILD)/sweep
$(BUILD)/mirror: src/mirror.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@
$(BUILD)/sweep: src/eval.c FORCE | $(BUILD)
	$(CC) $(FLAGS) -DSWEEP=1 $< -lm -o $@

$(BUILD)/wells: src/wells.c FORCE | $(BUILD)
	$(CC) $(FLAGS) $< -lm -o $@

.PHONY: probes bench
bench: | $(BUILD)
	$(CC) $(FLAGS) tests/bench.c -lm -o $(BUILD)/bench
	$(BUILD)/bench

# Fixed-length races. GENERATOR=<turbostack-gen checkout> plays its network instead of a Zen one.
$(BUILD)/race: src/race.c FORCE | $(BUILD)
ifdef GENERATOR
	$(CC) $(FLAGS) -c $(GENERATOR)/value.c -o $(BUILD)/value.o
	$(CC) $(FLAGS) -DGENERATOR=1 $< $(BUILD)/value.o -lm -o $@
else
	$(CC) $(FLAGS) $< -lm -o $@
endif
