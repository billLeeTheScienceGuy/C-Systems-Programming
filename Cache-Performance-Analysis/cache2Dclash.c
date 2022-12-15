/**
 * @file cache2Dclash.c
 * @brief Memory access benchmark engineered to induce cache associativity clashes.
 * @author Bill Lee
 * @date Fall 2022
 */

#define GLOBAL_N 10

/* Stored in the BSS segment */
int arr2D[128][8];

int main(void) 
{
    /* Stride-based traversal designed to map addresses to the same cache sets,
       forcing continuous eviction and demonstrating associativity limits */
    for (int a = 0; a < 100; a++) {
        for (int i = 0; i < 128; i = i + 64) {
            for (int j = 0; j < 8; j++) {
                arr2D[i][j] = a + i + j;
            }
        }
    }
    
    return 0;
}