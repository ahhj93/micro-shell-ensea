/** @file q3.c
 *  @brief Question 3 - Leaving with `exit` or ctrl+d. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "q3.h"

/** @brief Read a command from stdin.
 *  @param buffer Buffer of `MAX_COMMAND_LENGTH` bytes.
 *  @return Number of bytes read, `READ_EOF` on ctrl+d. */
ssize_t read_command(char* buffer) {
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

    return bytes_read;
}

/** @brief Old version (replaced in Q6): check for the exit command.
 *  @param command Command to check.
 *  @return `true` if it is `exit`. */
bool is_exit_command_old(char* command) {
    return strcmp(command, EXIT_COMMAND) == SUCCESS;
}
