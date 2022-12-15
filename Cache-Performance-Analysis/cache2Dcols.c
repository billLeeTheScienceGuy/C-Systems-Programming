/**
 * @file cache2Dcols.c
 * @brief 2D array column-major memory access benchmark.
 * @author Bill Lee
 * @date Fall 2022
 */

#define GLOBAL_N 10

/* Stored in the BSS segment */
int arr2D[3000][500];

int main(void) 
{
    /* Column-major traversal: deliberately breaks spatial locality 
       and induces severe cache thrashing */
    for (int j = 0; j < 500; j++) {
        for (int i = 0; i < 3000; i++) {
            arr2D[i][j] = i + j;
        }
    }
    
    return 0;
}