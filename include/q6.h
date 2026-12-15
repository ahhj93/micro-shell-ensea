#ifndef Q6_H
#define Q6_H

/* Question 6 - Executing a complex command (with arguments) */

#include <stdbool.h>
#include "common.h"

/* Split the command line into a NULL-terminated argument array
   (at least MAX_ARGUMENTS + 1 slots). Return the number of arguments. */
int parse_arguments(char* buffer, char* arguments[]);

/* Check if the command is the exit command */
bool is_exit_command(char* command);

/* Execute a command with its arguments using fork and exec */
void execute_command(char* arguments[], int* status, int* elapsed_time_ms);

#endif
