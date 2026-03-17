/* vim: set ts=4 sw=4 et tw=78 fo=cqt wm=0: */

/* tsh: Tiny SHell
 *
 * This file implements a table of builtin commands.
 */

// StudentID: 9DigitStudentID

#include "tsh.h"
#include <stdlib.h>
#include <termios.h>

struct builtin {
  const char *cmd;
  int (*func)(char *args[MAX_ARGS], int stdin, int stdout);
};

/* Handle a cd command.
 *
 * Returns: 0 on success, -errno on failure.
 *
 * Specifically:
 *   If the user attempts to change into a bad directory,
 *   this function should return -ENOENT.
 *
 *   Otherwise, pass through a reasonable error.
 */
int handle_cd(char *args[MAX_INPUT], int stdin, int stdout) {

  // You will implement this in Lab 2.
  // Just return 42 for now (for testing).
  return 42;
}

/* Handle an exit command. */
int handle_exit(char *args[MAX_ARGS], int stdin, int stdout) {
  /* Restore the terminal settings on exit */
  restore_terminal_settings();
  exit(0);
  return 0; // Does not actually return
}

static struct builtin builtins[] = {
    {"cd", handle_cd}, {"exit", handle_exit}, {NULL, NULL}};

/* This function checks if the command (args[0]) is a built-in.
 * If so, call the appropriate handler, and return 1.
 * If not, return 0.
 *
 * stdin and stdout are the file handles for standard in and standard out,
 * respectively. These may or may not be used by individual builtin commands.
 *
 * In Lab 2, and if job_id is not -1, creates a kiddo with the builtin
 * flag and a pid of zero, to prevent the shell from waiting on this,
 * since there is no child, in a subsequent call to wait_on_job().
 * For lab 1, just ignore the job_id.  So that lab 2 remains backward
 * compatible with lab 1, if job_id is -1, do not create the kiddo.
 *
 * Places the return value of the command in *retval.
 *
 * stdin and stdout should not be closed by this command.
 *
 * In the case of "exit", this function will not return.
 */
int handle_builtin(char *args[MAX_ARGS], int stdin, int stdout, int job_id,
                   int *retval) {
  int rv = 0;
  // Lab 1: Your Code Here
  // Comment this line once implemented.  This just suppresses
  // the unused variable warning from the compiler.
  (void)builtins;
  return rv;
}
