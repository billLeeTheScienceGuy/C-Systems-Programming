/**
 * @file mySigHandler.c
 * @brief Demonstrates timer-driven signals (SIGALRM) and user-defined signals (SIGUSR1).
 * @author Bill Lee
 * @date Fall 2022
 */

#include <signal.h>
#include <string.h>
#include <stdio.h>
#include <sys/types.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>

/* Global state tracking */
int SIGUSR1_number = 0;

/* Function Prototypes */
void signal_handler(int signal_number);
void signal_user_handler(int signal_number);
void signal_int_handler(int signal_number);

int main(void) 
{
    printf("PID and time print every 4 seconds.\n");
    printf("Type Ctrl-C to end the program.\n");

    /* Register SIGALRM Handler */
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = signal_handler;

    if (sigaction(SIGALRM, &sa, NULL) < 0) {
        fprintf(stderr, "Error: SIGALRM handler failed to register.\n");
        exit(1);
    }

    /* Register SIGUSR1 Handler */
    struct sigaction sig_user;
    memset(&sig_user, 0, sizeof(sig_user));
    sig_user.sa_handler = signal_user_handler;

    if (sigaction(SIGUSR1, &sig_user, NULL) < 0) {
        fprintf(stderr, "Error: SIGUSR1 handler failed to register.\n");
        exit(1);
    }

    /* Register SIGINT Handler */
    struct sigaction sig_int;
    memset(&sig_int, 0, sizeof(sig_int));
    sig_int.sa_handler = signal_int_handler;

    if (sigaction(SIGINT, &sig_int, NULL) < 0) {
        fprintf(stderr, "Error: SIGINT handler failed to register.\n");
        exit(1);
    }

    /* Arm initial timer */
    alarm(4);

    /* Suspend execution until a signal is caught */
    while (1) {
        pause();
    }

    return 0;
}

/**
 * @brief Intercepts SIGALRM, prints the system time, and rearms the timer.
 */
void signal_handler(int signal_number) 
{
    time_t t;
    if (time(&t) == -1) {
        fprintf(stderr, "Error: could not create time variable\n");
        exit(1);
    }

    int pid = getpid();
    printf("PID: %d | Current time: %s", pid, ctime(&t));

    /* Rearm the alarm for continuous execution */
    alarm(4);
}

/**
 * @brief Intercepts SIGUSR1 sent from external processes.
 */
void signal_user_handler(int signal_number) 
{
    printf("SIGUSR1 handled and counted!\n");
    SIGUSR1_number++;
}

/**
 * @brief Intercepts SIGINT to report external interaction counts before terminating.
 */
void signal_int_handler(int signal_number) 
{
    printf("\nSIGINT handled.\n");
    printf("SIGUSR1 was handled %d times.\n", SIGUSR1_number);
    printf("Exiting now.\n");
    exit(0);
}