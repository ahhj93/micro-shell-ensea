/** @file q5.h
 *  @brief Question 5 - Elapsed time in the prompt. */

#ifndef Q5_H
#define Q5_H

#include <time.h>
#include "common.h"

/** @brief Show the exit code or signal and the elapsed time in the prompt.
 *  @param status Status filled by `waitpid`.
 *  @param elapsed_time_ms Duration of the command in ms. */
void display_prompt(int status, int elapsed_time_ms);

/** @brief Compute the time between two `clock_gettime` calls.
 *  @param start Time before the command.
 *  @param stop Time after the command.
 *  @return Elapsed time in ms. */
int compute_elapsed_ms(struct timespec start, struct timespec stop);

/** @brief Old version (replaced in Q6): run a command, get its status and duration.
 *  @param command Name of the program to run.
 *  @param status Filled with the status from `waitpid`.
 *  @param elapsed_time_ms Filled with the duration in ms. */
void execute_command_old_q5(char* command, int* status, int* elapsed_time_ms);

#endif
