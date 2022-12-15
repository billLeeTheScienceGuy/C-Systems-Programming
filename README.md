# C Systems Programming & Machine Architecture Portfolio

## Overview
A comprehensive collection of low-level systems engineering projects engineered in C. This repository demonstrates proficiency in memory management, hardware-software interfacing, caching architectures, x86-64 assembly reverse engineering, and Unix system calls. 

Each subdirectory functions as an independent, standalone utility with its own build system and documentation.

## Repository Contents

### 1. Caesar Cipher Decoder
* **Focus:** Pointer arithmetic, bitwise operations, file I/O.
* **Description:** A cryptographic utility that decodes ciphertext using a dynamic, user-generated shift key calculated via an XOR reduction algorithm.

### 2. Sudoku Validator
* **Focus:** 2D matrix manipulation, CSV stream parsing, algorithmic constraints.
* **Description:** A validation engine that dynamically allocates multi-dimensional arrays to parse and verify 9x9 Sudoku board states from text files in O(N²) time.

### 3. Dynamic Memory Allocator (Heap Manager)
* **Focus:** Virtual memory, address alignment, fragmentation mitigation.
* **Description:** A custom replacement for the standard `malloc()` and `free()` libraries. Utilizes an implicit free list, best-fit placement algorithm, and heap-traversal coalescing to manage memory pages requested directly from the OS via `mmap()`.

### 4. Cache Performance Analysis
* **Focus:** Spatial and temporal locality, memory layouts.
* **Description:** A suite of benchmarking programs designed to generate specific memory traces to analyze CPU cache efficiency, demonstrating the architectural differences between row-major and column-major traversals.

### 5. LRU Cache Simulator
* **Focus:** Hardware simulation, eviction policies, command-line parsing.
* **Description:** A highly configurable CPU cache simulator that parses real-world Valgrind memory traces and applies a strict Least Recently Used (LRU) algorithm to track cache hits, misses, and evictions.

### 6. Reverse Engineering Safe Cracker
* **Focus:** x86-64 Assembly, binary analysis, `gdb`, control flow.
* **Description:** A cybersecurity and reverse engineering exercise. Involves disassembling raw ELF binaries without source code to analyze register states, stack frames, and jump tables to extract hidden passphrases.

### 7. Linux Signal Handlers
* **Focus:** Unix IPC (Inter-Process Communication), hardware exceptions, OS interrupts.
* **Description:** A collection of tools demonstrating the safe interception of asynchronous OS signals (SIGINT, SIGALRM, SIGUSR1) and hardware exceptions (SIGFPE) using the `sigaction` API and timer-driven syscalls.

## Technical Stack
* **Language:** C (GNU C99)
* **Architecture:** x86-64 / i686 (32-bit & 64-bit environments)
* **Tools:** GCC, Make, GDB (GNU Debugger), Valgrind
* **OS / APIs:** Linux, POSIX System Calls (`mmap`, `kill`, `alarm`, `sigaction`)