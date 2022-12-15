/**
 * @file cache1D.c
 * @brief 1D array sequential memory access benchmark.
 * @author Bill Lee
 * @date Fall 2022
 */

#define GLOBAL_N 10

/* Stored in the BSS segment to avoid stack overflow */
int arr[100000];

int main(void) 
{
    /* Sequential access pattern maximizing spatial locality */
    for (int i = 0; i < 100000; i++) {
        arr[i] = i;
    }
    
    return 0;
}