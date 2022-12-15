# Custom Dynamic Memory Allocator (Heap Manager)

## Overview
A custom dynamic memory allocator engineered in C, designed to replace the standard library `malloc()` and `free()` functions. This project manages heap memory at the system level by directly requesting virtual memory pages via `mmap()` and managing allocations using an implicit free list architecture.

## Architecture & Features
* **Placement Policy:** Implements a **Best-Fit** search algorithm to minimize internal and external heap fragmentation.
* **Memory Management:** Utilizes block headers with bit-masking to track block size and allocation status (LSB status bits).
* **Coalescing:** Features a heap-traversal coalescing algorithm to merge adjacent free blocks and combat memory fragmentation.
* **Alignment:** Enforces strict 8-byte payload alignment for hardware compatibility.

## Build & Test
This project includes a standard `Makefile` to compile the allocator into a shared object library (`libheap.so`), alongside a comprehensive suite of C-based unit tests to verify alignment, padding, and edge-case memory coalescing.

```bash
# Build the shared library
make

# Execute the unit test suite
cd tests
make
```