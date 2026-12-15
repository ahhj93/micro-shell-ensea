#ifndef Q1_H
#define Q1_H

/* Question 1 - Welcome message and prompt */

#include "common.h"

#define WELCOME_MESSAGE "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"

/* Raw write on stdout: printf does not mix well with read/write */
void write_string(char* str);

#endif
