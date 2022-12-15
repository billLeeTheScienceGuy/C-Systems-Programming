/**
 * @file loop.c
 * @brief Infinite loop utility used as a target process for testing IPC signals.
 * @author Bill Lee
 * @date Fall 2022
 */

int main(void) 
{
    /* Keep the process alive to accept incoming signals */
    while (1) {
        /* Intentionally empty */
    }
    
    return 0;
}