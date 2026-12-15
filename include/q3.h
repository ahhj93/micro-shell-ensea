/** @file q3.h
 *  @brief Question 3 - Leaving with `exit` or ctrl+d. */

#ifndef Q3_H
#define Q3_H

#include <stdbool.h>
#include <sys/types.h>
#include "common.h"

#define EXIT_COMMAND "exit"             /**< Command that quits the shell. */
#define GOODBYE_MESSAGE "Bye bye...\n"  /**< Shown when the shell quits. */
#define NEWLINE "\n"                    /**< Printed after ctrl+d. */
#define READ_EOF 0                      /**< Return value of `read` on ctrl+d. */

/** @brief Read a command from stdin.
 *  @param buffer Buffer of `MAX_COMMAND_LENGTH` bytes.
 *  @return Number of bytes read, `READ_EOF` on ctrl+d. */
ssize_t read_command(char* buffer);

/** @brief Old version (replaced in Q6): check for the exit command.
 *  @param command Command to check.
 *  @return `true` if it is `exit`. */
bool is_exit_command_old(char* command);

#endif
