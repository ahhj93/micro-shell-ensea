#ifndef Q5_H
#define Q5_H

/* Question 5 - Elapsed time in the prompt */

#include <time.h>
#include "common.h"

/* Display the prompt with the exit status or signal number and the elapsed time in milliseconds */
void display_prompt(int status, int elapsed_time_ms);

/* Return the time between start and stop in milliseconds */
int compute_elapsed_ms(struct timespec start, struct timespec stop);

/* Old version (replaced in Q6): execute a command and give back its status and duration */
void execute_command_old_q5(char* command, int* status, int* elapsed_time_ms);

#endif
