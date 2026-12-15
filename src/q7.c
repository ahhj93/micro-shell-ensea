/** @file q7.c
 *  @brief Question 7 - Redirections with `<` and `>`. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include "q5.h"
#include "q7.h"

#define INPUT_REDIRECTION "<"   /**< Redirects stdin from a file. */
#define OUTPUT_REDIRECTION ">"  /**< Redirects stdout to a file. */
/** rw-r--r-- for files created by `>`:
 *  S_IRUSR / S_IWUSR: owner can read / write,
 *  S_IRGRP: group can read, S_IROTH: others can read. */
#define OUTPUT_FILE_MODE (S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH)

/** @brief Remove the `<` and `>` redirections from the arguments.
 *  @param arguments `NULL`-terminated argument array.
 *  @param input_file Filled with the file after `<`, or `NULL`.
 *  @param output_file Filled with the file after `>`, or `NULL`.
 *  @return `false` if a redirection has no file name. */
bool parse_redirections(char* arguments[], char** input_file, char** output_file) {
    *input_file = NULL;
    *output_file = NULL;
    int write_index = 0;

    for (int read_index = 0; arguments[read_index] != NULL; read_index++) {
        bool is_input =
            strncmp(arguments[read_index], INPUT_REDIRECTION, strlen(INPUT_REDIRECTION)) == SUCCESS;
        bool is_output =
            strncmp(arguments[read_index], OUTPUT_REDIRECTION, strlen(OUTPUT_REDIRECTION)) == SUCCESS;

        if (is_input || is_output) {
            char* file_name = arguments[read_index + 1];
            if (file_name == NULL) {
                return false;
            }
            if (is_input) {
                *input_file = file_name;
            }
            else {
                *output_file = file_name;
            }
            read_index++; // Skip the file name
        }
        else {
            // Keep this argument: move it to the first free slot
            arguments[write_index] = arguments[read_index];
            write_index++;
        }
    }
    arguments[write_index] = NULL;

    return true;
}

/** @brief Replace a file descriptor with a file.
 *  @param file_name File to open.
 *  @param flags Flags for `open`.
 *  @param target_fd `STDIN_FILENO` or `STDOUT_FILENO`. */
void redirect(char* file_name, int flags, int target_fd) {
    // The mode (permissions) is only used when flags contain O_CREAT
    int fd = open(file_name, flags, OUTPUT_FILE_MODE);
    if (fd == ERROR) {
        perror(file_name);
        exit(EXIT_FAILURE);
    }
    if (dup2(fd, target_fd) == ERROR) {
        perror("dup2");
        exit(EXIT_FAILURE);
    }
    // target_fd now points to the file
    close(fd);
}

/** @brief Run a command with its arguments and redirections.
 *  @param arguments `NULL`-terminated argument array.
 *  @param input_file File for stdin, or `NULL`.
 *  @param output_file File for stdout, or `NULL`.
 *  @param status Filled with the status from `waitpid`.
 *  @param elapsed_time_ms Filled with the duration in ms. */
void execute_command(char* arguments[], char* input_file, char* output_file,
        int* status, int* elapsed_time_ms) {
    struct timespec start, stop;
    clock_gettime(CLOCK_MONOTONIC, &start);
    pid_t pid = fork();

    if (pid == ERROR) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    else if (pid == CHILD_PROCESS) {
        // Redirections are done in the child so the shell keeps its own stdin/stdout
        if (input_file != NULL) {
            // '<': the file must already exist
            // O_RDONLY: open for reading only
            redirect(input_file, O_RDONLY, STDIN_FILENO);
        }
        if (output_file != NULL) {
            // '>': flags combined with '|'
            // O_WRONLY: open for writing only
            // O_CREAT:  create the file if it does not exist
            // O_TRUNC:  empty the file if it already exists
            redirect(output_file, O_WRONLY | O_CREAT | O_TRUNC, STDOUT_FILENO);
        }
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
