/** @file q4.c
 *  @brief Question 4 - Exit code or signal in the prompt. */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include "q1.h"
#include "q4.h"

/* "%%" prints a literal '%' with snprintf */
#define EXIT_PROMPT_FORMAT_OLD "enseash [exit:%d] %% "    /**< Prompt after a normal exit. */
#define SIGNAL_PROMPT_FORMAT_OLD "enseash [sign:%d] %% "  /**< Prompt after a signal. */

/** @brief Old version (replaced in Q5): show the exit code or signal in the prompt.
 *  @param status Status filled by `waitpid`. */
void display_prompt_old(int status) {
    char prompt_buffer[MAX_COMMAND_LENGTH];
    if (WIFEXITED(status)) {
        snprintf(prompt_buffer, sizeof(prompt_buffer), EXIT_PROMPT_FORMAT_OLD, WEXITSTATUS(status));
    }
    else if (WIFSIGNALED(status)) {
        snprintf(prompt_buffer, sizeof(prompt_buffer), SIGNAL_PROMPT_FORMAT_OLD, WTERMSIG(status));
    }
    else {
        snprintf(prompt_buffer, sizeof(prompt_buffer), "%s", PROMPT);
    }
    write_string(prompt_buffer);
}

/** @brief Old version (replaced in Q5): run a command and get its status.
 *  @param command Name of the program to run.
 *  @param status Filled with the status from `waitpid`. */
void execute_command_old_q4(char* command, int* status) {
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
    }
}
