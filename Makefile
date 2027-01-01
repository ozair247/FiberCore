CC = gcc

CFLAGS = -std=c11 -Wall -Wextra -Werror -g -Iinclude -Isrc
BENCH_CFLAGS = -std=c11 -Wall -Wextra -Werror -O2 -Iinclude -Isrc

SRC = src/fiber.c src/scheduler.c src/queue.c src/sync.c

BUILD_DIR = build
BENCH_DIR = $(BUILD_DIR)/bench

LIB = $(BUILD_DIR)/libfibercore.a
BENCH_LIB = $(BENCH_DIR)/libfibercore.a

TEST_SOURCES = $(wildcard tests/test_*.c)
TEST_BINS = $(patsubst tests/%.c,$(BUILD_DIR)/%,$(TEST_SOURCES))

BENCH_OBJECTS = $(BENCH_DIR)/fiber.o \
                $(BENCH_DIR)/scheduler.o \
                $(BENCH_DIR)/queue.o \
                $(BENCH_DIR)/sync.o

.PHONY: all test benchmark benchmark_yield benchmark_semaphore clean

all: $(LIB) $(TEST_BINS)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BENCH_DIR):
	mkdir -p $(BENCH_DIR)

$(BUILD_DIR)/fiber.o: src/fiber.c src/fiber_internal.h include/fiber.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/scheduler.o: src/scheduler.c src/fiber_internal.h include/fiber.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/queue.o: src/queue.c src/fiber_internal.h include/fiber.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/sync.o: src/sync.c src/fiber_internal.h include/fiber.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(LIB): $(BUILD_DIR)/fiber.o $(BUILD_DIR)/scheduler.o $(BUILD_DIR)/queue.o $(BUILD_DIR)/sync.o
	ar rcs $@ $^

$(BUILD_DIR)/%: tests/%.c $(LIB) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< $(LIB) -o $@

$(BENCH_DIR)/fiber.o: src/fiber.c src/fiber_internal.h include/fiber.h | $(BENCH_DIR)
	$(CC) $(BENCH_CFLAGS) -c $< -o $@

$(BENCH_DIR)/scheduler.o: src/scheduler.c src/fiber_internal.h include/fiber.h | $(BENCH_DIR)
	$(CC) $(BENCH_CFLAGS) -c $< -o $@

$(BENCH_DIR)/queue.o: src/queue.c src/fiber_internal.h include/fiber.h | $(BENCH_DIR)
	$(CC) $(BENCH_CFLAGS) -c $< -o $@

$(BENCH_DIR)/sync.o: src/sync.c src/fiber_internal.h include/fiber.h | $(BENCH_DIR)
	$(CC) $(BENCH_CFLAGS) -c $< -o $@

$(BENCH_LIB): $(BENCH_OBJECTS)
	ar rcs $@ $^

$(BENCH_DIR)/benchmark_yield: benchmarks/benchmark_yield.c $(BENCH_LIB)
	$(CC) $(BENCH_CFLAGS) $< $(BENCH_LIB) -pthread -o $@

$(BENCH_DIR)/benchmark_semaphore: benchmarks/benchmark_semaphore.c $(BENCH_LIB)
	$(CC) $(BENCH_CFLAGS) $< $(BENCH_LIB) -pthread -o $@

benchmark_yield: $(BENCH_DIR)/benchmark_yield
	./$(BENCH_DIR)/benchmark_yield

benchmark_semaphore: $(BENCH_DIR)/benchmark_semaphore
	./$(BENCH_DIR)/benchmark_semaphore

benchmark: benchmark_yield benchmark_semaphore

test: all
	@set -e; \
	for test in $(TEST_BINS); do \
		echo ""; \
		echo "========================================"; \
		echo "Running $$test"; \
		echo "========================================"; \
		./$$test; \
	done
	@echo ""
	@echo "ALL TESTS PASSED!"

clean:
	rm -rf $(BUILD_DIR)
