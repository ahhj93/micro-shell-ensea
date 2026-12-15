/** @file q2.h
 *  @brief Question 2 - REPL: read a command and execute it. */

#ifndef Q2_H
#define Q2_H

#include "common.h"

/** @brief Old version (replaced in Q3): read a command from stdin.
 *  @param buffer Buffer of `MAX_COMMAND_LENGTH` bytes. */
void read_command_old(char* buffer);

/** @brief Old version (replaced in Q4): run a command without arguments.
 *  @param command Name of the program to run. */
void execute_command_old_q2(char* command);

#endif
