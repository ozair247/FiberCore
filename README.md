# FiberCore
### A User-Level Threading Library with Scheduling and Synchronization

FiberCore is a lightweight user-level threading library developed in C11 for the Operating Systems Lab semester project.

It uses the POSIX `ucontext` API to create and switch between independent user-level execution contexts. All fibers execute within a single kernel thread; they are not separate kernel threads.

## Project Objectives

- Create and manage user-level fibers with independent stacks.
- Implement cooperative Round Robin scheduling.
- Support context switching, yielding and fiber termination.
- Implement synchronization primitives with blocking and waking.
- Demonstrate synchronization through the producer-consumer problem.
- Implement priority scheduling and timer-based preemption.
- Evaluate performance against POSIX thread operations.

## Current Implementation

### Stage 1 — Core Fiber System

| Feature | Description | Status |
|---|---|---|
| Fiber creation | Creates fibers with independent stacks | Complete |
| Context management | Uses `getcontext()`, `makecontext()` and `swapcontext()` | Complete |
| Round Robin scheduling | Executes ready fibers in FIFO order | Complete |
| Cooperative yielding | Allows fibers to voluntarily yield execution | Complete |
| Fiber termination | Supports explicit and normal completion | Complete |
| Fiber identification | Provides `fiber_self()` | Complete |
| Memory cleanup | Reclaims completed fiber resources | Complete |
| Core tests | Tests creation, scheduling, yielding and cleanup | Complete |

### Stage 2 — Synchronization

| Feature | Description | Status |
|---|---|---|
| Fiber blocking | Blocks a running fiber when a resource is unavailable | Complete |
| Fiber waking | Moves blocked fibers back to the ready queue | Complete |
| Wait queues | FIFO queues for synchronization waiters | Complete |
| Mutex | Lock, unlock, ownership tracking and destruction | Complete |
| Mutex handoff | Transfers ownership to the next FIFO waiter | Complete |
| Counting semaphore | Wait, post, blocking and waking | Complete |
| Condition variable | Wait, signal and broadcast | Complete |
| Producer-consumer | One-slot buffer coordinated by two semaphores | Complete |
| Synchronization tests | Tests blocking, ownership, multiple waiters and broadcast | Complete |

The scheduler returns `-1` when it has no runnable fibers but one or more fibers remain blocked. A later post or signal can wake fibers, after which `fiber_run()` can be called again.

### Stage 3 — Advanced Scheduling

| Feature | Description | Status |
|---|---|---|
| Priority levels | LOW, NORMAL and HIGH | Complete |
| Priority scheduling | Selects the highest effective-priority ready fiber | Complete |
| FIFO tie-breaking | Preserves FIFO ordering among equal priorities | Complete |
| Priority aging | Gradually increases the effective priority of waiting fibers | Complete |
| Timer preemption | Uses `setitimer()` and `SIGALRM` with a 10 ms interval | Complete |
| Signal masking | Protects scheduler and synchronization critical sections | Complete |
| Preemption testing | Tests CPU-bound fibers and multiple-fiber execution | Complete |
| Timer lifecycle | Tests repeated scheduler runs and timer restoration | Complete |

New fibers use NORMAL priority by default. Applications can change and retrieve priorities using `fiber_set_priority()` and `fiber_get_priority()`.

Priority aging helps lower-priority fibers make progress when higher-priority fibers repeatedly execute.

Timer-based preemption allows CPU-bound fibers to be interrupted without requiring voluntary yielding.

### Stage 4 — Evaluation and Finalization

| Feature | Description | Status |
|---|---|---|
| Yield benchmark | Compares FiberCore yielding with POSIX thread scheduling operations | Complete |
| Semaphore benchmark | Compares FiberCore semaphore ping-pong with POSIX semaphores | Complete |
| Optimized benchmark build | Uses separate benchmark build settings with `-O2` | Complete |
| Performance evaluation | Conducts five trials and calculates average execution times | Complete |
| Correctness testing | Runs the automated test suite | Complete |
| Benchmark report | Documents methodology, results and limitations | Complete |

#### Benchmark Results

**Yield benchmark:** 1,000,000 yield operations across five trials.

| Metric | FiberCore | POSIX threads |
|---|---:|---:|
| Average execution time | 1122.53 ms | 268.23 ms |
| Average time per operation | 1122.53 ns | 268.23 ns |

**Semaphore ping-pong benchmark:** 500,000 iterations per participant across five trials.

| Metric | FiberCore | POSIX semaphores |
|---|---:|---:|
| Average execution time | 2331.79 ms | 2010.31 ms |

The results show higher execution overhead for FiberCore in these tested workloads. These measurements are environment-dependent and should not be interpreted as universal performance comparisons because user-level fibers and POSIX threads use different execution models.

The complete benchmark methodology and results are documented in `STAGE4_BENCHMARK_REPORT.md`.

## Architecture

- **fiber.c** — Fiber creation, execution trampoline, yielding, termination and identification.
- **scheduler.c** — Scheduler initialization, scheduling, timer handling and finished-fiber cleanup.
- **queue.c** — FIFO queue operations.
- **sync.c** — Fiber wait queues, blocking/waking and synchronization primitives.

Each fiber has its own execution context and stack. The scheduler maintains ready and finished queues. Synchronization objects maintain their own FIFO wait queues; the global blocked count tracks the number of blocked fibers.

## Project Structure

```text
FiberCore/
├── include/
│   └── fiber.h
├── src/
│   ├── fiber.c
│   ├── fiber_internal.h
│   ├── queue.c
│   ├── scheduler.c
│   └── sync.c
├── tests/
│   ├── test_blocked.c
│   ├── test_condition.c
│   ├── test_condition_broadcast.c
│   ├── test_create.c
│   ├── test_exit.c
│   ├── test_header.c
│   ├── test_init.c
│   ├── test_internal.c
│   ├── test_invalid_create.c
│   ├── test_many_fibers.c
│   ├── test_multiple_runs.c
│   ├── test_mutex.c
│   ├── test_mutex_ownership.c
│   ├── test_preemption.c
│   ├── test_preemption_lifecycle.c
│   ├── test_preemption_multiple.c
│   ├── test_preemption_sync.c
│   ├── test_priority.c
│   ├── test_priority_aging.c
│   ├── test_queue.c
│   ├── test_repeated_yield.c
│   ├── test_scheduler.c
│   ├── test_scheduler_state.c
│   ├── test_self.c
│   ├── test_semaphore.c
│   ├── test_semaphore_multiple.c
│   └── test_ucontext.c
├── examples/
│   └── producer_consumer.c
├── benchmarks/
│   ├── benchmark_yield.c
│   └── benchmark_semaphore.c
├── Makefile
├── README.md
└── STAGE4_BENCHMARK_REPORT.md
```

## Requirements

- Linux
- GCC
- GNU Make
- POSIX `ucontext` support

## Build and Test

Build the library and test programs:

```bash
make clean
make
```

Run all automatically discovered tests:

```bash
make test
```

The test target builds and runs every `tests/test_*.c` program.

Run the performance benchmarks:

```bash
make benchmark
```

## Producer-Consumer Demonstration

Compile and run the one-slot producer-consumer example:

```bash
gcc -std=c11 -Wall -Wextra -Werror -g \
    -Iinclude -Isrc \
    examples/producer_consumer.c \
    build/libfibercore.a \
    -o build/producer_consumer

./build/producer_consumer
```

The producer and consumer coordinate access to a shared one-slot buffer using two counting semaphores: `empty_slots` and `full_slots`.

## Initial Yield Benchmark

An initial Stage 1 benchmark measured one million cooperative yield operations using two fibers and `clock_gettime()` with `CLOCK_MONOTONIC`.

| Metric | Initial baseline |
|---|---:|
| Yield operations | 1,000,000 |
| Total execution time | 486.86 ms |
| Average time per yield | 486.86 ns |

A later initial-stage run measured 1,025.72 ns per yield. These measurements were preliminary and should not be compared directly with the formal Stage 4 results because the library and benchmark executable did not both use consistent optimization settings.

The Stage 4 benchmarks provide the formal performance evaluation.

## Software Engineering Process

FiberCore was developed incrementally, with implementation divided into four stages.

- **Stage 1 — Core implementation:** Developed fiber creation, independent execution stacks, context switching, cooperative scheduling and termination.
- **Stage 2 — Synchronization:** Added blocking and waking mechanisms, mutexes, semaphores, condition variables and a producer-consumer demonstration.
- **Stage 3 — Advanced scheduling:** Added priority-based scheduling, priority aging and timer-based preemption.
- **Stage 4 — Evaluation:** Developed performance benchmarks, evaluated execution times and documented the results.

### Version Control

Git and GitHub were used to maintain the project source code and track development changes. Development work was committed to the repository, and a feature branch and pull request were used for the Stage 4 contribution before it was merged into the main branch.

### Testing and Validation

The project was tested using automated C test programs covering fiber creation, scheduling, context switching, termination, synchronization, priority handling and preemption.

The benchmark programs were also executed over five trials to compare average execution times.

## Current Limitations

- All fibers execute within a single kernel thread.
- A blocking system call can block the entire process thread, including all fibers.
- Synchronization primitives are intended for fibers managed by the same FiberCore scheduler.
- Timer-based preemption uses the process-wide `ITIMER_REAL` timer and `SIGALRM`, which may conflict with applications that independently use these facilities.
- Calling `swapcontext()` from a signal handler is not guaranteed to be async-signal-safe by POSIX. The timer-preemption implementation is Linux-oriented and educational, not a portable production-grade preemption mechanism.
- Signal masking protects critical sections but does not eliminate every limitation of asynchronous signal-based context switching.

## Academic Project

**Course:** Operating Systems Lab (LAB-217)  
**Section:** C  
**Project:** FiberCore — A User-Level Threading Library with Scheduling and Synchronization
