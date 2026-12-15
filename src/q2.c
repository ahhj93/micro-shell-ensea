/** @file q2.c
 *  @brief Question 2 - REPL: read a command and execute it. */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include "q2.h"

void read_command_old(char* buffer) {
    // Keep one byte for the '\0' terminator
    ssize_t bytes_read = read(STDIN_FILENO, buffer, MAX_COMMAND_LENGTH - 1);
    if (bytes_read == ERROR) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    buffer[bytes_read] = '\0'; // '\0' terminate the string
    if (bytes_read > 0 && buffer[bytes_read - 1] == '\n') {
        buffer[bytes_read - 1] = '\0'; // Remove the newline character
    }
}

void execute_command_old_q2(char* command) {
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
        waitpid(pid, (int*) NULL, NO_WAIT_OPTIONS);
    }
}
