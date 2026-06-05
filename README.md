# Concurrent Root Finding

A small C++ project demonstrating a parallel bisection method for finding roots of nonlinear functions using OpenMP.

## Overview

- `dynamic_function(x, t)`: time-varying function using `x^3 - x - 2 + 0.1*sin(t + x)`
- `static_function(x, t)`: time-invariant function using `x^3 - x^2 + 2`

The implementation splits the search interval into multiple subintervals and runs concurrent bisection searches using OpenMP threads.

## Key features

- Parallel interval partitioning with `NUM_THREADS = 6`
- Bisection root finding in each thread
- Dynamic root interval adjustment for the time-dependent function
- Execution time reporting for both function searches

## Files

- `root_find.cpp` - main source file implementing the parallel bisection algorithm
- `Makefile` - build instructions

## Requirements

- C++ compiler with OpenMP support (e.g. `g++`)
- GNU Make

## Build

From the project root:

```bash
make
```

This produces the executable `root_find`.

## Run

Execute the binary directly:

```bash
./root_find
```

The program prints:

- per-thread interval assignments
- candidate root values found by each thread
- the selected root for each evaluation step
- the function value at the chosen root
- elapsed execution time for dynamic and static search phases

## Implementation details

- `bisection(...)` splits the range `[a, b]` into `NUM_THREADS` equal parts.
- Each thread checks its assigned subinterval for a sign change.
- If a sign change is found, the thread performs standard bisection to approximate the root.
- The first valid root is recorded and the parallel region is canceled to stop other threads.
- For the dynamic function, the search interval is updated based on the previous root and estimated motion.

## Customization

- Change `NUM_THREADS` in `root_find.cpp` to adjust parallelism.
- Modify the initial search interval in `main()` (`a = -100`, `b = 100`).
- Adjust the time horizon with `time = 10` for the dynamic search.

## Clean

Remove the generated executable:

```bash
make clean
```
