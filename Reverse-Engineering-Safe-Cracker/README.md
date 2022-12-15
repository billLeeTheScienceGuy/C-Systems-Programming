# x86-64 Reverse Engineering: Safe Cracker

## Overview
This project is a deep-dive into reverse engineering, x86-64 Assembly, and binary security analysis. The objective was to "crack" a series of simulated software safes (compiled Linux ELF binaries) provided without source code. By analyzing the raw machine instructions, I mapped out the underlying logic, stack frames, and control flow to extract the necessary passphrases to bypass the alarm systems.

## Technical Skills Demonstrated
* **Static Analysis:** Utilized `objdump` to disassemble binary executables and analyze control flow graphs, loop structures, and jump conditions.
* **Dynamic Analysis:** Deployed `gdb` (GNU Debugger) to step through live execution, set breakpoints, inspect CPU registers (`%rax`, `%rdi`, etc.), and monitor memory addresses in real-time.
* **Architecture Mastery:** Demonstrated a deep understanding of the x86-64 System V AMD64 ABI calling conventions, stack frame allocation, pointer arithmetic, and standard C-library dynamic linking.

## Repository Contents
* **`*.solution` files:** These contain the final, reverse-engineered passphrases required to bypass the security checks of each respective binary phase.
* **`safe_decompiled.c`:** A conceptual C reconstruction of the binary logic, reverse-engineered from the assembly instructions to demonstrate how the machine code translates back into high-level language structures.