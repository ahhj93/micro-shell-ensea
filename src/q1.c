/** @file q1.c
 *  @brief Question 1 - Welcome message and prompt. */

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "q1.h"

void write_string(char* str) {
    if (write(STDOUT_FILENO, str, strlen(str)) == ERROR) {
        perror("write");
    }
}
