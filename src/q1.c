#include <string.h>
#include <unistd.h>
#include "q1.h"

void write_string(char* str) {
    write(STDOUT_FILENO, str, strlen(str));
}
