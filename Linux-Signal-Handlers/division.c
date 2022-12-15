/**
 * @file division.c
 * @brief Demonstrates handling of hardware exceptions (SIGFPE) and graceful termination (SIGINT).
 * @author Bill Lee
 * @date Fall 2022
 */

#include <signal.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/* Global state for operational tracking */
int total_count = 0; 

/* Function Prototypes */
void signal_user_terminate(int signal_number);
void signal_user_divide_zero(int signal_number);

int main(void) 
{
    struct sigaction sig_terminate;
    memset(&sig_terminate, 0, sizeof(sig_terminate));
    sig_terminate.sa_handler = signal_user_terminate;

    if (sigaction(SIGINT, &sig_terminate, NULL) < 0) {
        fprintf(stderr, "Error: SIGINT handler failed to register.\n");
        exit(1);
    }

    struct sigaction sig_div_zero;
    memset(&sig_div_zero, 0, sizeof(sig_div_zero));
    sig_div_zero.sa_handler = signal_user_divide_zero;

    if (sigaction(SIGFPE, &sig_div_zero, NULL) < 0) {
        fprintf(stderr, "Error: SIGFPE handler failed to register.\n");
        exit(1);
    }

    /* Infinite loop processing user division input */
    while (1) {
        char buffer_first[100];
        char buffer_second[100];

        printf("Enter first integer: ");
        if (fgets(buffer_first, sizeof(buffer_first), stdin) == NULL) exit(1);
        int input_first = atoi(buffer_first);

        printf("Enter second integer: ");
        if (fgets(buffer_second, sizeof(buffer_second), stdin) == NULL) exit(1);
        int input_second = atoi(buffer_second);

        printf("%i / %i is %i with a remainder of %i\n", 
                input_first, input_second, 
                input_first / input_second, input_first % input_second);

        total_count++;
    }

    return 0;
}

/**
 * @brief Intercepts SIGINT to report statistics before graceful termination.
 */
void signal_user_terminate(int signal_number) 
{
    printf("\nTotal number of operations completed successfully: %i\n", total_count);
    printf("The program will be terminated.\n");
    exit(0);
}

/**
 * @brief Intercepts SIGFPE to prevent core dumps on divide-by-zero.
 */
void signal_user_divide_zero(int signal_number) 
{
    printf("Error: a division by 0 operation was attempted.\n");
    printf("Total number of operations completed successfully: %i\n", total_count);
    printf("The program will be terminated.\n");
    exit(0);
}