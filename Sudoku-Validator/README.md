# Sudoku Validator

## Overview
A C-based validation engine designed to evaluate 2D puzzle grids against standard Sudoku constraints. The program parses comma-separated (CSV) board states from text files, dynamically allocates the memory required to represent the matrix, and algorithmically verifies the integrity of every row and column.

## Architecture & Features
* **Dynamic Memory Management:** Constructs a 2D matrix on the heap using arrays of pointers, ensuring memory can scale dynamically based on the board dimensions provided in the input file. 
* **CSV Parsing:** Utilizes `getline()` and `strtok()` to safely parse delimited text streams and translate raw string data into a multidimensional integer grid.
* **Algorithmic Constraint Checking:** Evaluates the matrix in O(N^2) time complexity, utilizing frequency-tracking arrays to detect invalid duplicates or out-of-bounds values in both rows and columns.

## Build & Execute
Compile the validator using standard GCC:

```bash
gcc -Wall -m32 -o check_board check_board.c
```

Execute the program by passing a target board file as a command-line argument:
```bash
# Example using an included test board
./check_board board1.txt
```