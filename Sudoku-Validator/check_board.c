/**
 * @file check_board.c
 * @brief Validates 2D matrix states for Sudoku-style puzzle mechanics from a CSV text file.
 * @author Bill Lee
 * @date Fall 2022
 */
   
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
     
char *DELIM = ","; 
     
/**
 * @brief Extracts the dimension size of the board from the first line of the file.
 * @param fptr Pointer to the active file stream.
 * @param size Pointer to the integer where the size will be stored.
 */
void get_board_size(FILE *fptr, int *size) 
{      
    char *line1 = NULL;
    size_t len = 0;

    if (getline(&line1, &len, fptr) == -1) {
        fprintf(stderr, "Error reading the input file.\n");
        exit(1);
    }

    char *size_chars = strtok(line1, DELIM);
    if (size_chars != NULL) {
        *size = atoi(size_chars);
    } else {
        *size = 0;
    }

    /* Free memory dynamically allocated by getline */
    free(line1);
}

/**
 * @brief Evaluates whether the board adheres to standard Sudoku row and column constraints.
 * @param board Heap-allocated 2D array representing the board state.
 * @param size Number of rows and columns in the board.
 * @return 1 if valid, 0 if invalid.
 */
int valid_board(int **board, int size) 
{
    /* Board sizes are strictly constrained between 1 and 9 */
    if (size < 1 || size > 9) {
        return 0;
    }

    /* Validate Rows for duplicates and out-of-bounds numbers */
    for (int i = 0; i < size; i++) {
        int seen[10] = {0}; 
        for (int j = 0; j < size; j++) {
            int val = *(*(board + i) + j); 
            
            /* 0 represents a blank space and is ignored for duplicate checking */
            if (val != 0) {
                if (val < 1 || val > size || seen[val] == 1) {
                    return 0;
                }
                seen[val] = 1;
            }
        }
    }

    /* Validate Columns for duplicates and out-of-bounds numbers */
    for (int j = 0; j < size; j++) {
        int seen[10] = {0};
        for (int i = 0; i < size; i++) {
            int val = *(*(board + i) + j);
            
            if (val != 0) {
                if (val < 1 || val > size || seen[val] == 1) {
                    return 0;
                }
                seen[val] = 1;
            }
        }
    }

    return 1;   
}    
  
/**
 * @brief Application entry point. Handles CLA parsing, memory management, and file I/O.
 * @param argc Number of command line arguments.
 * @param argv Array of command line argument strings.
 * @return 0 upon successful execution.
 */
int main(int argc, char **argv) 
{              
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <board_file.txt>\n", *(argv + 0));
        exit(1);
    }

    FILE *fp = fopen(*(argv + 1), "r");
    if (fp == NULL) {
        fprintf(stderr, "Can't open file for reading.\n");
        exit(1);
    }

    int size;
    get_board_size(fp, &size);

    /* Dynamically allocate a 2D array of pointers to row vectors */
    int **board = (int **)malloc(size * sizeof(int *));
    if (board == NULL) exit(1);

    for (int i = 0; i < size; i++) {
        *(board + i) = (int *)malloc(size * sizeof(int));
        if (*(board + i) == NULL) exit(1);
    }

    char *line = NULL;
    size_t len = 0;
    char *token = NULL;

    /* Parse CSV stream and populate the 2D matrix */
    for (int i = 0; i < size; i++) {
        if (getline(&line, &len, fp) == -1) {
            fprintf(stderr, "Error while reading line %i of the file.\n", i + 2);
            exit(1);
        }

        token = strtok(line, DELIM);
        for (int j = 0; j < size; j++) {
            if (token != NULL) {
                *(*(board + i) + j) = atoi(token);
                token = strtok(NULL, DELIM);
            } else {
                *(*(board + i) + j) = 0; /* Default empty cells to 0 */
            }
        }
    }

    /* Output evaluation result */
    if (valid_board(board, size)) {
        printf("valid\n");
    } else {
        printf("invalid\n");
    }

    /* Systemic release of dynamically allocated heap resources */
    free(line);

    for (int i = 0; i < size; i++) {
        free(*(board + i));
    }
    free(board);

    if (fclose(fp) != 0) {
        fprintf(stderr, "Error while closing the file.\n");
        exit(1);
    } 
     
    return 0;       
}