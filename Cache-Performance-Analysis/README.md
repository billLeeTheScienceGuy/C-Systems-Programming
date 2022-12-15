# Cache Performance & Memory Access Patterns

## Overview
A suite of C-based benchmarking programs engineered to demonstrate the drastic impact of memory access patterns on CPU cache efficiency. These programs generate predictable memory traces to analyze spatial locality, temporal locality, and cache associativity limits.

## Benchmarks Included

* **`cache1D.c`**: Demonstrates baseline spatial locality by iterating through a 1D contiguous array sequentially.
* **`cache2Drows.c`**: Demonstrates optimal spatial locality in a 2D matrix. By iterating in row-major order (matching C's memory layout), this pattern maximizes cache line utilization.
* **`cache2Dcols.c`**: Demonstrates cache thrashing and poor spatial locality. Iterating in column-major order forces the CPU to load a new cache line for nearly every access, resulting in severe cache miss penalties.
* **`cache2Dclash.c`**: Engineered to deliberately induce cache associativity clashes. By utilizing specific block strides, this program maps multiple memory addresses to the same cache sets, forcing evictions and demonstrating the limitations of set-associative cache designs.

## Compilation & Profiling
Compile using standard GCC with optimizations disabled to preserve the raw memory access patterns:

```bash
gcc -O0 -o cache1D cache1D.c
gcc -O0 -o cache2Drows cache2Drows.c
gcc -O0 -o cache2Dcols cache2Dcols.c
gcc -O0 -o cache2Dclash cache2Dclash.c
```