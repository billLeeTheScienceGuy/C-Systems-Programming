# Unix Signal Handling & Inter-Process Communication (IPC)

## Overview
A suite of C programs engineered to demonstrate low-level Unix signal handling, hardware exception catching, and Inter-Process Communication (IPC). These utilities utilize the `sigaction` API to safely intercept asynchronous OS-level interrupts and modify default process execution behavior.

## Utilities Included

* **`division.c`**: Demonstrates hardware exception handling. Intercepts `SIGFPE` (Divide by Zero) to prevent core dumps and handles `SIGINT` to gracefully terminate the program while reporting successful operation statistics.
* **`mySigHandler.c`**: Demonstrates timer-driven execution and user-defined signals. Utilizes the `alarm()` syscall to trigger recurring `SIGALRM` events and tracks instances of `SIGUSR1` sent from external processes.
* **`sendsig.c`**: A custom command-line interface wrapping the `kill()` system call. Used to transmit specific signals (`SIGINT` or `SIGUSR1`) to targeted Process IDs (PIDs) for IPC testing.
* **`loop.c`**: A lightweight infinite-loop process used strictly as a running target to receive and test signals sent via `sendsig`.

## Compilation
Compile the suite using standard GCC:
```bash
gcc -Wall -m32 -o division division.c
gcc -Wall -m32 -o mySigHandler mySigHandler.c
gcc -Wall -m32 -o sendsig sendsig.c
gcc -Wall -m32 -o loop loop.c
```