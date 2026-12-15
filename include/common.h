/** @file common.h
 *  @brief Constants shared by several questions. */

#ifndef COMMON_H
#define COMMON_H

#define PROMPT "enseash % "        /**< Prompt shown before each command. */
#define MAX_COMMAND_LENGTH 1024    /**< Size of the command buffer. */
#define MAX_ARGUMENTS 64           /**< Maximum number of arguments. */

#define ERROR -1                   /**< Return value of a failed system call. */
#define SUCCESS 0                  /**< Return value of `strcmp` on equal strings. */
#define CHILD_PROCESS 0            /**< Return value of `fork` in the child. */
#define NO_WAIT_OPTIONS 0          /**< No option for `waitpid`. */

#endif
