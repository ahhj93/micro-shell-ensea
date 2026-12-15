/** @file q4.h
 *  @brief Question 4 - Exit code or signal in the prompt. */

#ifndef Q4_H
#define Q4_H

#include "common.h"

/** @brief Old version (replaced in Q5): show the exit code or signal in the prompt.
 *  @param status Status filled by `waitpid`. */
void display_prompt_old(int status);

/** @brief Old version (replaced in Q5): run a command and get its status.
 *  @param command Name of the program to run.
 *  @param status Filled with the status from `waitpid`. */
void execute_command_old_q4(char* command, int* status);

#endif
