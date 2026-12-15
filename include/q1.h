/** @file q1.h
 *  @brief Question 1 - Welcome message and prompt. */

#ifndef Q1_H
#define Q1_H

#include "common.h"

/** @brief Shown when the shell starts. */
#define WELCOME_MESSAGE "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"

/** @brief Write a string on stdout with `write` (not `printf`).
 *  @param str Null-terminated string. */
void write_string(char* str);

#endif
