/**
 * @file sendsig.c
 * @brief Custom CLI utility wrapping the kill() system call for IPC testing.
 * @author Bill Lee
 * @date Fall 2022
 */

#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <string.h>
#include <ctype.h>

/* Function Prototypes */
void send_sig_int(int pid);
void send_sig_siguser1(int pid);

int main(int argc, char *argv[]) 
{
    if (argc != 3) {
        fprintf(stderr, "Usage: sendsig <signal type> <pid>\n");
        exit(1);
    }

    char *pid_str = argv[2];
    for (int i = 0; pid_str[i] != '\0'; i++) {
        if (!isdigit((unsigned char)pid_str[i])) {
            fprintf(stderr, "Usage: sendsig <signal type> <pid>\n");
            exit(1);
        }
    }

    int target_pid = atoi(pid_str);
    char *signal_arg = argv[1];

    if (strcmp(signal_arg, "-i") == 0) {
        send_sig_int(target_pid);
    } 
    else if (strcmp(signal_arg, "-u") == 0) {
        send_sig_siguser1(target_pid);
    } 
    else {
        fprintf(stderr, "Usage: sendsig <signal type> <pid>\n");
        exit(1);
    }

    return 0;
}

/**
 * @brief Transmits a SIGINT signal to the specified process ID.
 */
void send_sig_int(int pid) 
{
    if (kill(pid, SIGINT) < 0) {
        fprintf(stderr, "Error: cannot send SIGINT\n");
        exit(1);
    }
}

/**
 * @brief Transmits a SIGUSR1 signal to the specified process ID.
 */
void send_sig_siguser1(int pid) 
{
    if (kill(pid, SIGUSR1) < 0) {
        fprintf(stderr, "Error: cannot send SIGUSR1\n");
        exit(1);
    }
}