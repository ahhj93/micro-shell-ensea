/** @file enseash.c
 *  @brief ENSEA micro shell: main loop using the functions of each question. */

#include <stdio.h>
#include <stdlib.h>
#include "common.h"
#include "q1.h"
#include "q2.h"
#include "q3.h"
#include "q4.h"
#include "q5.h"
#include "q6.h"
#include "q7.h"

/** @brief Read, run and show the result of each command until `exit` or ctrl+d.
 *  @return `EXIT_SUCCESS`. */
int main() {
    write_string(WELCOME_MESSAGE);

    char buffer[MAX_COMMAND_LENGTH];
    char* arguments[MAX_ARGUMENTS + 1]; // +1 for the NULL terminator
    char* input_file;
    char* output_file;
    int status;
    int elapsed_time_ms;

    write_string(PROMPT);
    while (true) {
        if (read_command(buffer) == READ_EOF) {
            write_string(NEWLINE);
            break;
        }

        parse_arguments(buffer, arguments);

        if (is_exit_command(arguments[0])) {
            break;
        }

        if (parse_redirections(arguments, &input_file, &output_file) == false) {
            perror("Redirection error: missing file name");
            write_string(PROMPT);
            continue;
        }

        execute_command(arguments, input_file, output_file, &status, &elapsed_time_ms);
        display_prompt(status, elapsed_time_ms);
    }

    write_string(GOODBYE_MESSAGE);
    return EXIT_SUCCESS;
}
