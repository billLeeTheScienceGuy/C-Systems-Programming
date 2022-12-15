/**
 * @file cache2Drows.c
 * @brief 2D array row-major memory access benchmark.
 * @author Bill Lee
 * @date Fall 2022
 */

#define GLOBAL_N 10

/* Stored in the BSS segment */
int arr2D[3000][500];

int main(void) 
{
    /* Row-major traversal: optimal for C's contiguous memory layout */
    for (int i = 0; i < 3000; i++) {
        for (int j = 0; j < 500; j++) {
            arr2D[i][j] = i + j;
        }
    }
    
    return 0;
}