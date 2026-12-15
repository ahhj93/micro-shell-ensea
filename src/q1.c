/** @file q1.c
 *  @brief Question 1 - Welcome message and prompt. */

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "q1.h"

/** @brief Write a string on stdout with `write` (not `printf`).
 *  @param str Null-terminated string. */
void write_string(char* str) {
    if (write(STDOUT_FILENO, str, strlen(str)) == ERROR) {
        perror("write");
    }
}
