/** @file q7.h
 *  @brief Question 7 - Redirections with `<` and `>`. */

#ifndef Q7_H
#define Q7_H

#include <stdbool.h>
#include "common.h"

/** @brief Remove the `<` and `>` redirections from the arguments.
 *  @param arguments `NULL`-terminated argument array (modified).
 *  @param input_file Filled with the file after `<`, or `NULL`.
 *  @param output_file Filled with the file after `>`, or `NULL`.
 *  @return `false` if a redirection has no file name. */
bool parse_redirections(char* arguments[], char** input_file, char** output_file);

/** @brief Replace a file descriptor with a file (`open`, `dup2`), in the child.
 *  @param file_name File to open.
 *  @param flags Flags for `open`.
 *  @param target_fd `STDIN_FILENO` or `STDOUT_FILENO`. */
void redirect(char* file_name, int flags, int target_fd);

/** @brief Run a command with its arguments and redirections.
 *  @param arguments `NULL`-terminated argument array.
 *  @param input_file File for stdin, or `NULL`.
 *  @param output_file File for stdout, or `NULL`.
 *  @param status Filled with the status from `waitpid`.
 *  @param elapsed_time_ms Filled with the duration in ms. */
void execute_command(char* arguments[], char* input_file, char* output_file,
                     int* status, int* elapsed_time_ms);

#endif
