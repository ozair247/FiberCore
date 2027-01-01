# FiberCore — Stage 4 Benchmark Report

## Benchmarking and Final Validation

**Project:** FiberCore Operating Systems Lab
**Course:** LAB-217
**Section:** C
**Stage:** 4 — Benchmarking, Evaluation and Finalization

---

## 1. Introduction

Stage 4 focuses on evaluating the performance of the FiberCore user-level threading library and comparing its performance with POSIX threading and synchronization mechanisms.

Two benchmarks were conducted:

1. **Yielding performance:** FiberCore `fiber_yield()` compared with pthread `sched_yield()`.
2. **Semaphore ping-pong performance:** FiberCore semaphores compared with POSIX semaphores used by pthreads.

Both benchmarks were compiled with optimization enabled (`-O2`) and executed over five trials.

The purpose of these benchmarks is to evaluate the performance of the implemented fiber scheduling and synchronization mechanisms under the tested workloads.

## 2. Test Environment

The benchmarks were executed in the following environment:

- Operating System: Ubuntu Linux
- Environment: VirtualBox virtual machine
- Compiler: GCC
- Programming Language: C11
- Build System: GNU Make
- Optimization Level: `-O2`
- Timing Method: `CLOCK_MONOTONIC`
- Yield benchmark: 1,000,000 total yield calls per implementation
- Semaphore benchmark: 500,000 iterations per participant
- Number of trials: 5 for each benchmark

The benchmarks were executed in a virtualized environment. Results may vary depending on host-system load and virtual machine scheduling.

## 3. Benchmark Methodology

### 3.1 Yield Benchmark

The yield benchmark compares:

- FiberCore's cooperative `fiber_yield()` operation.
- POSIX `sched_yield()` called by pthreads.

Each implementation performs a total of 1,000,000 yield calls per trial.

For FiberCore, the benchmark measures initialization, fiber creation and scheduler execution.

For the pthread implementation, the benchmark measures thread creation, execution and joining.

Five trials are performed, and the average execution time is calculated.

### 3.2 Semaphore Ping-Pong Benchmark

The semaphore benchmark evaluates synchronization overhead using two participants and two semaphores.

The initial semaphore values are:

- Semaphore A: 1
- Semaphore B: 0

Participant A waits on semaphore A and posts semaphore B. Participant B waits on semaphore B and posts semaphore A. This creates an alternating ping-pong synchronization pattern.

The benchmark compares:

- FiberCore fibers using FiberCore semaphores.
- POSIX pthreads using POSIX semaphores.

Each participant performs 500,000 iterations.

The benchmark includes initialization, participant creation, synchronization operations and cleanup in the measured execution time.

Five trials are performed for each implementation.

## 4. Benchmark Results

### 4.1 Yield Benchmark Results

Total yield calls per implementation: 1,000,000.

| Trial | FiberCore (ms) | pthread (ms) |
|---|---:|---:|
| 1 | 1045.78 | 260.28 |
| 2 | 970.05 | 247.08 |
| 3 | 972.14 | 278.72 |
| 4 | 1018.72 | 305.91 |
| 5 | 1055.16 | 302.78 |
| **Average** | **1012.37** | **278.96** |

Average time per yield:

| Implementation | Average time per yield |
|---|---:|
| FiberCore | 1012.37 ns |
| pthread | 278.96 ns |

In this benchmark, FiberCore took approximately 3.63 times as long as the pthread implementation.

The results show that the FiberCore yield workload required more execution time in the tested environment. This is expected to depend on the scheduling mechanisms and overhead involved in each implementation.

### 4.2 Semaphore Ping-Pong Results

Iterations per participant: 500,000.

| Trial | FiberCore (ms) | POSIX (ms) |
|---|---:|---:|
| 1 | 2906.25 | 1603.93 |
| 2 | 2227.30 | 2836.32 |
| 3 | 2230.61 | 3528.04 |
| 4 | 2838.78 | 6512.92 |
| 5 | 2315.78 | 2669.81 |
| **Average** | **2503.74** | **3430.20** |

FiberCore completed the semaphore benchmark approximately 1.37 times faster than the POSIX implementation on average in this workload.

POSIX execution time varied considerably between trials. In particular, Trial 4 took noticeably longer than the other POSIX trials. This demonstrates that system load and scheduling can affect individual measurements.

## 5. Performance Analysis

### 5.1 Yield Performance

The yield benchmark showed that the pthread implementation completed the measured workload faster than FiberCore.

FiberCore's average execution time was 1012.37 ms, compared with 278.96 ms for pthreads.

This difference can be influenced by the scheduling and context-switching overhead of the two implementations.

FiberCore uses a user-level scheduler to manage fibers within one kernel thread. The pthread implementation uses operating-system-managed threads and the operating system's scheduling mechanism.

The two operations do not provide identical scheduling behaviour, so the results should be interpreted as a comparison of the tested workloads rather than a universal performance measurement.

### 5.2 Semaphore Performance

The semaphore benchmark showed that FiberCore completed the tested ping-pong workload faster on average.

FiberCore's average execution time was 2503.74 ms, compared with 3430.20 ms for POSIX semaphores.

However, the POSIX results showed considerable variation between trials. Therefore, the observed difference should not be treated as proof that FiberCore semaphores are universally faster.

The results indicate that FiberCore's synchronization implementation performed well under this particular workload and test environment.

## 6. Limitations

The benchmark results have several limitations:

1. **Virtualization:** The benchmarks were executed inside VirtualBox, so host-system activity and virtualization overhead may affect timing.
2. **Limited trials:** Five trials were performed for each benchmark. More trials would provide a stronger statistical basis.
3. **Scheduling differences:** FiberCore and POSIX use different scheduling mechanisms, so their yield and semaphore operations are not perfectly equivalent.
4. **Single-threaded fiber execution:** FiberCore fibers execute within one kernel thread and do not run in parallel across multiple CPU cores.
5. **Timer preemption:** FiberCore's scheduler uses a 10 ms `SIGALRM` timer. Timer-driven preemption may also affect benchmark execution time.
6. **System load:** Background processes and host-system activity can cause variations between benchmark trials.
7. **Cleanup differences:** The yield benchmark measures FiberCore initialization, fiber creation and scheduler execution, but does not include an explicit scheduler shutdown operation. The pthread measurement includes thread creation and joining.

These limitations should be considered when interpreting the benchmark results.

## 7. Testing and Validation

The FiberCore project was tested using the test suite provided in the repository.

The following validation steps were completed:

- A separate optimized FiberCore library was built for benchmarking using `-O2`.
- The yield benchmark completed all five trials.
- The semaphore ping-pong benchmark completed all five trials.
- Both benchmarks were executed successfully through the `make benchmark` target.
- The corrected benchmark source files were tested successfully.
- The project test suite was executed using `make test`.
- All 27 test programs passed successfully.

The tests cover fiber creation, execution, yielding, termination, scheduling, priority handling, synchronization primitives and preemption-related behaviour.

**Final test result: ALL TESTS PASSED.**

## 8. Conclusion

Stage 4 benchmarking and validation were carried out successfully.

The benchmarks evaluated FiberCore's yielding and semaphore synchronization performance against POSIX alternatives.

In the measured environment, the average yield benchmark times were:

- FiberCore: 1012.37 ms
- pthread: 278.96 ms

The average semaphore ping-pong times were:

- FiberCore: 2503.74 ms
- POSIX: 3430.20 ms

The results show that pthreads completed the yield benchmark faster, while FiberCore completed the semaphore benchmark faster on average in the tested workload.

These findings are specific to the benchmark design and virtualized test environment. They should not be interpreted as universal performance claims.

All 27 project tests passed, and both benchmark programs executed successfully. The project therefore completed its Stage 4 benchmarking and validation activities.

## 9. Final Remarks

FiberCore demonstrates the implementation of a user-level threading library with cooperative scheduling, synchronization primitives, priority-based scheduling and timer-driven preemption.

The final stage evaluated its performance, documented the results and verified the implementation through the project test suite.

Possible future improvements include additional benchmark workloads, more repeated trials, improved timing analysis and further scheduler optimization.
