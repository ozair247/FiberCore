# FiberCore
### A User-Level Threading Library with Scheduling and Synchronization

FiberCore is a lightweight user-level threading library developed in C for the Operating Systems Lab semester project.

The project demonstrates how user-level execution contexts can be created, scheduled, switched, and managed within a single operating-system thread using the POSIX `ucontext` API.

## Project Objectives

- Understand user-level thread management and context switching.
- Implement cooperative Round Robin scheduling.
- Manage independent execution stacks for fibers.
- Implement synchronization primitives.
- Evaluate scheduling performance against native threading mechanisms.

## Current Implementation — Stage 1

The current version implements the core cooperative fiber scheduler.

| Feature | Description | Status |
|---|---|---|
| Fiber creation | Creates fibers with independent stacks | Complete |
| Context management | Uses `getcontext()`, `makecontext()`, and `swapcontext()` | Complete |
| Round Robin scheduling | Executes ready fibers in FIFO order | Complete |
| Cooperative yielding | Allows fibers to voluntarily give up execution | Complete |
| Fiber termination | Supports explicit and normal fiber completion | Complete |
| Fiber identification | Provides `fiber_self()` | Complete |
| Memory cleanup | Reclaims completed fiber resources | Complete |
| Automated tests | Tests core functionality and scheduling | Complete |
| Initial benchmark | Measures cooperative yield performance | Complete |

## Architecture

FiberCore currently consists of three main implementation components:

- **fiber.c** — Fiber creation, initialization of execution contexts, yielding, termination, and identification.
- **scheduler.c** — Scheduler initialization, Round Robin execution, and finished-fiber cleanup.
- **queue.c** — FIFO queue operations used by the scheduler.

Each fiber has its own execution context, stack, identifier, and execution state.

The scheduler maintains ready, blocked, and finished queues. In the current Stage 1 implementation, the ready and finished queues are actively used.

## Project Structure

```text
FiberCore/
├── include/
│   └── fiber.h
├── src/
│   ├── fiber.c
│   ├── fiber_internal.h
│   ├── queue.c
│   └── scheduler.c
├── tests/
│   ├── test_create.c
│   ├── test_exit.c
│   ├── test_header.c
│   ├── test_init.c
│   ├── test_internal.c
│   ├── test_invalid_create.c
│   ├── test_many_fibers.c
│   ├── test_multiple_runs.c
│   ├── test_queue.c
│   ├── test_repeated_yield.c
│   ├── test_scheduler.c
│   ├── test_scheduler_state.c
│   ├── test_self.c
│   └── test_ucontext.c
├── benchmarks/
│   └── benchmark_yield.c
├── Makefile
├── README.md
└── .gitignore
```

## Requirements

- Linux operating system
- GCC compiler
- GNU Make
- POSIX `ucontext` support

## Build Instructions

Clone the repository and enter its directory:

```bash
git clone <repository-url>
cd FiberCore
```

Build the library and test programs:

```bash
make
```

Run all automated tests:

```bash
make test
```

Remove generated build files:

```bash
make clean
```

The build uses C11 with compiler warnings enabled and treated as errors.

## Initial Benchmark

The initial benchmark measures the time required to execute one million cooperative yield operations using two user-level fibers.

The benchmark uses `clock_gettime()` with `CLOCK_MONOTONIC` for elapsed-time measurement.

**Initial baseline:**

| Metric | Result |
|---|---:|
| Total yield operations | 1,000,000 |
| Total execution time | 486.86 ms |
| Average time per yield | 486.86 ns |

This is a preliminary measurement of the complete cooperative yield and scheduler-dispatch path, not the isolated cost of `swapcontext()`.

The result is environment-dependent and will be revisited during the final comparative benchmarking stage.

## Planned Development

### Stage 2 — Synchronization

- User-level mutex implementation
- Counting semaphore implementation
- Condition variables
- Blocking and waking fibers
- Producer-consumer demonstration

### Stage 3 — Advanced Scheduling

- Priority-based scheduling
- Aging to reduce starvation
- Optional timer-based preemption
- Signal handling and safe context switching

### Stage 4 — Evaluation and Finalization

- Comparative benchmarks against POSIX threads
- Synchronization and scheduling tests
- Performance analysis
- Demonstrations and final project documentation

## Current Limitations

- Scheduling is cooperative: a fiber must yield or terminate to allow another fiber to execute.
- All fibers execute within a single kernel thread.
- A blocking system call can block the entire process thread, including all fibers.
- Synchronization primitives and advanced scheduling are planned for subsequent stages.

## Academic Project

**Course:** Operating Systems Lab (LAB-217)  
**Section:** C  
**Project:** FiberCore — A User-Level Threading Library with Scheduling and Synchronization
