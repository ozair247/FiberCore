CC = gcc

CFLAGS = -std=c11 -Wall -Wextra -Werror -g -Iinclude -Isrc

SRC = src/fiber.c src/scheduler.c src/queue.c src/sync.c

BUILD_DIR = build

LIB = $(BUILD_DIR)/libfibercore.a

TEST_SOURCES = $(wildcard tests/test_*.c)

TEST_BINS = $(patsubst tests/%.c,$(BUILD_DIR)/%,$(TEST_SOURCES))

.PHONY: all test benchmark clean

all: $(LIB) $(TEST_BINS)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/fiber.o: src/fiber.c src/fiber_internal.h include/fiber.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c src/fiber.c -o $@

$(BUILD_DIR)/scheduler.o: src/scheduler.c src/fiber_internal.h include/fiber.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c src/scheduler.c -o $@

$(BUILD_DIR)/queue.o: src/queue.c src/fiber_internal.h include/fiber.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c src/queue.c -o $@

$(BUILD_DIR)/sync.o: src/sync.c src/fiber_internal.h include/fiber.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c src/sync.c -o $@

$(LIB): $(BUILD_DIR)/fiber.o $(BUILD_DIR)/scheduler.o $(BUILD_DIR)/queue.o $(BUILD_DIR)/sync.o
	ar rcs $@ $^

$(BUILD_DIR)/%: tests/%.c $(LIB) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< $(LIB) -o $@

$(BUILD_DIR)/benchmark_yield: benchmarks/benchmark_yield.c $(LIB) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -O2 $< $(LIB) -o $@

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

benchmark: $(BUILD_DIR)/benchmark_yield
	./$(BUILD_DIR)/benchmark_yield

clean:
	rm -rf $(BUILD_DIR)
