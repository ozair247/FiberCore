# FiberCore — Stage 4 Benchmark Report
## Benchmarking and Final Validation

### 1. Objective

The purpose of Stage 4 is to evaluate FiberCore's performance by comparing its user-level fiber operations with corresponding POSIX threading and synchronization operations.

Two benchmarks were conducted:

1. Yielding performance: FiberCore `fiber_yield()` compared with pthread `sched_yield()`.
2. Semaphore ping-pong performance: FiberCore semaphores compared with POSIX semaphores used by pthreads.

Both benchmarks were compiled with optimization enabled (`-O2`) and executed over five trials.

### 2. Test Environment

| Component | Configuration |
|---|---|
| Operating system | Ubuntu Linux |
| Execution environment | Ubuntu running inside VirtualBox |
| Compiler | GCC 14.2.0 |
| Kernel version | 6.14.0-37-generic |
| Available CPUs | 2 |
| Fiber stack size | 64 KB |
| Fiber timer interval | 10 ms |
| Compiler optimization | `-O2` |
| Number of trials | 5 |

The benchmarks were executed in a virtualized environment. Results may vary depending on host-system load and virtual machine scheduling.

### 3. Methodology

#### 3.1 Yield Benchmark

The yield benchmark compares:

- FiberCore's cooperative `fiber_yield()` operation.
- POSIX `sched_yield()` called by pthreads.

Each implementation performs a total of 1,000,000 yield calls per trial.

FiberCore uses two fibers sharing a counter. The pthread implementation uses two threads, each performing 500,000 iterations. An atomic counter is used for the pthread implementation.

Execution time is measured using `clock_gettime(CLOCK_MONOTONIC)`.

The corrected timing methodology includes FiberCore initialization and fiber creation before scheduler execution. For pthreads, timing includes thread creation, execution and joining.

Five trials are performed, and the average execution time is calculated.

#### 3.2 Semaphore Ping-Pong Benchmark

The semaphore benchmark evaluates synchronization overhead using two participants and two semaphores.

The initial semaphore values are:

- Semaphore A: 1
- Semaphore B: 0

Participant A waits on semaphore A and posts semaphore B. Participant B waits on semaphore B and posts semaphore A. This creates an alternating ping-pong synchronization pattern.

Each participant performs 500,000 iterations per trial.

The benchmark compares:

- FiberCore's `fiber_sem_wait()` and `fiber_sem_post()` operations.
- POSIX `sem_wait()` and `sem_post()` operations executed by two pthreads.

The corrected timing methodology includes initialization, participant creation, execution and synchronization-object cleanup for both implementations.

Execution time is measured using `clock_gettime(CLOCK_MONOTONIC)`.

Five trials are performed for each implementation.

### 4. Benchmark Results

#### 4.1 Yield Benchmark Results

Total yield calls per implementation: 1,000,000.

| Trial | FiberCore (ms) | pthread (ms) |
|---|---:|---:|
| 1 | 1012.54 | 287.12 |
| 2 | 994.44 | 269.31 |
| 3 | 1189.95 | 309.35 |
| 4 | 1226.95 | 247.01 |
| 5 | 1188.76 | 228.38 |
| **Average** | **1122.53** | **268.23** |

Average time per yield:

| Implementation | Average time per yield |
|---|---:|
| FiberCore | 1122.53 ns |
| pthread | 268.23 ns |

In this benchmark, FiberCore took approximately 4.19 times as long as the pthread implementation.

The results show that the FiberCore yield workload required more execution time in the tested environment. The measurements should be interpreted in the context of the different scheduling mechanisms used by the two implementations.

#### 4.2 Semaphore Ping-Pong Results

Iterations per participant: 500,000.

| Trial | FiberCore (ms) | POSIX (ms) |
|---|---:|---:|
| 1 | 2423.16 | 1838.28 |
| 2 | 2283.06 | 2610.16 |
| 3 | 2372.58 | 2141.20 |
| 4 | 2265.89 | 1682.39 |
| 5 | 2314.24 | 1779.54 |
| **Average** | **2331.79** | **2010.31** |

FiberCore took approximately 1.16 times as long as the POSIX implementation on average.

POSIX execution time varied between trials. In Trial 2, the POSIX implementation took longer than FiberCore, demonstrating that system load and scheduling can affect individual measurements.

### 5. Results Interpretation

The measurements show that the POSIX implementations completed both benchmark workloads faster on average in the tested environment.

The yield benchmark compares operations at different scheduling levels. FiberCore's `fiber_yield()` switches execution through its user-level scheduler, whereas `sched_yield()` requests that the operating-system scheduler yield the current pthread's processor time. These operations do not guarantee identical scheduling behavior.

Similarly, the semaphore benchmark compares FiberCore's fiber-level synchronization with POSIX semaphore synchronization between kernel threads.

FiberCore fibers execute within one kernel thread, whereas pthreads are kernel threads that may execute on separate CPU cores. Consequently, the two implementations have different scheduling and execution characteristics.

The results therefore provide a practical performance comparison for the tested workloads, not a claim that the operations are identical or that one approach is universally faster.

### 6. Limitations

The following limitations should be considered when interpreting the results:

1. **Virtualization:** The benchmarks were executed inside VirtualBox, so host-system activity and virtualization overhead may affect timing.
2. **Limited trials:** Five trials were performed for each benchmark. More trials would provide a stronger statistical basis.
3. **Scheduling differences:** FiberCore and POSIX use different scheduling mechanisms, so their yield and semaphore operations are not perfectly equivalent.
4. **Execution models:** FiberCore fibers share one kernel thread, while pthreads can execute on separate CPU cores.
5. **Timer preemption:** FiberCore's scheduler uses a 10 ms `SIGALRM` timer. Timer-driven preemption may also affect benchmark execution time.
6. **System load:** CPU scheduling and background activity can cause variation between runs.
7. **Cleanup differences:** The yield benchmark measures FiberCore initialization, fiber creation and scheduler execution, but does not include an explicit scheduler shutdown operation. The pthread measurement includes thread creation and joining.
8. **Portability:** FiberCore uses POSIX `ucontext` and signal-based timer handling. Its behavior and performance may vary across operating systems and environments.

### 7. Final Validation

The following validation activities were completed:

- The project was built successfully using the Makefile.
- All 27 existing test programs compiled successfully.
- The existing test suite completed with `ALL TESTS PASSED!`.
- A separate optimized FiberCore library was built for benchmarking using `-O2`.
- The yield benchmark completed all five trials.
- The semaphore ping-pong benchmark completed all five trials.
- Both benchmarks were executed successfully through the `make benchmark` target.
- The corrected benchmark source files were tested successfully.

### 8. Conclusion

Stage 4 benchmarking and validation were carried out successfully.

The benchmarks evaluated FiberCore's yielding and semaphore synchronization performance against POSIX alternatives.

In the measured environment, the average yield benchmark times were 1122.53 ms for FiberCore and 268.23 ms for pthreads. The average semaphore ping-pong times were 2331.79 ms for FiberCore and 2010.31 ms for POSIX semaphores.

These results provide useful performance information about FiberCore's current implementation. They also demonstrate the importance of consistent timing boundaries and consideration of different scheduling models when comparing user-level fibers with kernel threads.

The complete test suite also passed all 27 tests, providing additional validation of the project's functionality.
