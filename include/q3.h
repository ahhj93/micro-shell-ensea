#ifndef Q3_H
#define Q3_H

/* Question 3 - Leaving with 'exit' or ctrl+d */

#include <stdbool.h>
#include <sys/types.h>
#include "common.h"

#define EXIT_COMMAND "exit"
#define GOODBYE_MESSAGE "Bye bye...\n"
#define NEWLINE "\n"
#define READ_EOF 0

/* Read a command from stdin into the provided buffer (MAX_COMMAND_LENGTH bytes).
   Return the number of bytes read, READ_EOF on ctrl+d. */
ssize_t read_command(char* buffer);

/* Old version (replaced in Q6): check if the command is the exit command */
bool is_exit_command_old(char* command);

#endif
