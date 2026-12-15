/** @file q6.c
 *  @brief Question 6 - Executing a complex command (with arguments). */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "q3.h"
#include "q5.h"
#include "q6.h"

#define ARGUMENT_DELIMITERS " "  /**< Characters that separate arguments. */

/** @brief Split the command line into arguments with `strtok`.
 *  @param buffer Command line.
 *  @param arguments Filled with the arguments, ends with `NULL`.
 *  @return Number of arguments. */
int parse_arguments(char* buffer, char* arguments[]) {
    int argument_count = 0;
    // Use strtok to split the buffer into arguments based on delimiters
    char* argument = strtok(buffer, ARGUMENT_DELIMITERS);

    while (argument != NULL && argument_count < MAX_ARGUMENTS) {
        arguments[argument_count++] = argument;
        argument = strtok(NULL, ARGUMENT_DELIMITERS);
    }
    arguments[argument_count] = NULL;

    return argument_count;
}

/** @brief Check for the exit command.
 *  @param command Command to check.
 *  @return `true` if it is `exit`. */
bool is_exit_command(char* command) {
    return strncmp(command, EXIT_COMMAND, sizeof(EXIT_COMMAND)) == SUCCESS;
}

/** @brief Old version (replaced in Q7): run a command with its arguments (`execvp`).
 *  @param arguments `NULL`-terminated argument array.
 *  @param status Filled with the status from `waitpid`.
 *  @param elapsed_time_ms Filled with the duration in ms. */
void execute_command_old_q6(char* arguments[], int* status, int* elapsed_time_ms) {
    struct timespec start, stop;
    clock_gettime(CLOCK_MONOTONIC, &start);
    pid_t pid = fork();

    if (pid == ERROR) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    else if (pid == CHILD_PROCESS) {
        // Change execlp to execvp to handle commands with a list of arguments
        execvp(arguments[0], arguments);
        perror("execvp"); // Only reached if exec failed
        exit(EXIT_FAILURE);
    }

    else {
        // Parent process
        // Wait for the child process to finish
        waitpid(pid, status, NO_WAIT_OPTIONS);
        clock_gettime(CLOCK_MONOTONIC, &stop);
        *elapsed_time_ms = compute_elapsed_ms(start, stop);
    }
}
