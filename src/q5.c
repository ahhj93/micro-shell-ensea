/** @file q5.c
 *  @brief Question 5 - Elapsed time in the prompt. */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include "q1.h"
#include "q5.h"

/* "%%" prints a literal '%' with snprintf */
#define EXIT_PROMPT_FORMAT "enseash [exit:%d|%d ms] %% "    /**< Prompt after a normal exit. */
#define SIGNAL_PROMPT_FORMAT "enseash [sign:%d|%d ms] %% "  /**< Prompt after a signal. */

#define MS_PER_SEC 1000                                     /**< Milliseconds in one second. */
#define NS_PER_MS 1000000                                   /**< Nanoseconds in one millisecond. */

void display_prompt(int status, int elapsed_time_ms) {
    char prompt_buffer[MAX_COMMAND_LENGTH];
    if (WIFEXITED(status)) {
        snprintf(
            prompt_buffer,
            sizeof(prompt_buffer),
            EXIT_PROMPT_FORMAT,
            WEXITSTATUS(status),
            elapsed_time_ms
        );
    }
    else if (WIFSIGNALED(status)) {
        snprintf(
            prompt_buffer,
            sizeof(prompt_buffer),
            SIGNAL_PROMPT_FORMAT,
            WTERMSIG(status),
            elapsed_time_ms
        );
    }
    else {
        snprintf(prompt_buffer, sizeof(prompt_buffer), "%s", PROMPT);
    }
    write_string(prompt_buffer);
}

int compute_elapsed_ms(struct timespec start, struct timespec stop) {
    return (stop.tv_sec - start.tv_sec) * MS_PER_SEC
         + (stop.tv_nsec - start.tv_nsec) / NS_PER_MS;
}

void execute_command_old_q5(char* command, int* status, int* elapsed_time_ms) {
    struct timespec start, stop;
    clock_gettime(CLOCK_MONOTONIC, &start);
    pid_t pid = fork();

    if (pid == ERROR) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    else if (pid == CHILD_PROCESS) {
        execlp(command, command, (char*) NULL);
        perror("execlp"); // Only reached if exec failed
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
