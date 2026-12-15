/** @file q6.h
 *  @brief Question 6 - Executing a complex command (with arguments). */

#ifndef Q6_H
#define Q6_H

#include <stdbool.h>
#include "common.h"

/** @brief Split the command line into arguments with `strtok`.
 *  @param buffer Command line.
 *  @param arguments Filled with the arguments, ends with `NULL`.
 *  @return Number of arguments. */
int parse_arguments(char* buffer, char* arguments[]);

/** @brief Check for the exit command.
 *  @param command Command to check.
 *  @return `true` if it is `exit`. */
bool is_exit_command(char* command);

/** @brief Old version (replaced in Q7): run a command with its arguments (`execvp`).
 *  @param arguments `NULL`-terminated argument array.
 *  @param status Filled with the status from `waitpid`.
 *  @param elapsed_time_ms Filled with the duration in ms. */
void execute_command_old_q6(char* arguments[], int* status, int* elapsed_time_ms);

#endif
