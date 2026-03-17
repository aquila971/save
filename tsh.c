/* vim: set ts=4 sw=4 et tw=78 fo=cqt wm=0: */
/* tsh: Tiny SHell */

// StudentID: 9DigitStudentID

#include "tsh.h"

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>

int main(int argc, char **argv, char **envp) {
  // flag that the program should end
  bool finished = 0;
  int input_fd = 0; // Default to stdin
  int ret = 0;
  int interactive;

  save_terminal_settings();

  // Lab 2:
  // Add support for parsing the -d option from the command line
  // and handling the case where a script is passed as input to your shell
  // Lab 2: Your code here

  // Differentiate interactive and non-interactive to handle an edge case in the
  // autograder
  interactive = isatty(input_fd);
  if ((!interactive) && errno != ENOTTY) {
    dprintf(2, "Bad input handle: %d\n", errno);
    return ret;
  }

  ret = init_cwd();
  if (ret) {
    dprintf(2, "Error initializing the current working directory: %d\n", ret);
    return ret;
  }

  ret = init_path();
  if (ret) {
    dprintf(2, "Error initializing the path table: %d\n", ret);
    return ret;
  }

  while (!finished) {

    int *length;
    // Buffer to hold input
    char cmd[MAX_INPUT];
    int cmd_lens;
    // Get a pointer to cmd that type-checks with char *
    char *buf = &cmd[0];
    char *parsed_commands[MAX_PIPELINE][MAX_ARGS];
    char *infile = NULL;
    char *outfile = NULL;
    int pipeline_steps = 0;
    char ctl_char = 0;

    if (!input_fd) {
      ret = print_prompt(interactive);
      if (ret <= 0) {
        // if we printed 0 bytes, this call failed and the program
        // should end -- this will likely never occur.
        finished = true;
        break;
      }
    }

    // Reset memory from the last iteration
    for (int i = 0; i < MAX_PIPELINE; i++) {
      for (int j = 0; j < MAX_ARGS; j++) {
        parsed_commands[i][j] = NULL;
      }
    }

    cmd_lens = 0;
    length = &cmd_lens;
    do {

      int len = 0;
      ctl_char = 0;

      // Read a line of input
      len = read_one_line(input_fd, &buf[*length], MAX_INPUT - *length,
                          interactive, 1, &ctl_char);

      *length += len;

      if (ctl_char) {
        switch (ctl_char) {
        case EOF_CODE:
          finished = true;
          break;
        default:
          dprintf(2, "Some other thing detected: %c!!\n", ctl_char);
          break;
        }
      }

      // If we get interrupted by a control char, continue collecting input
    } while (!finished && ctl_char);

    if (finished) {
      break;
    }

    // If we got an empty line, continue
    if (*length == 0) {
      continue;
    }

    // Pass it to the parser
    pipeline_steps = parse_line(buf, *length, parsed_commands, &infile,
                                &outfile);

    if (pipeline_steps < 0) {
      dprintf(2, "Parsing error.  Cannot execute command. %d\n",
              -pipeline_steps);
      continue;
    }

    // In Lab 2, you will need to add code to actually run the commands,
    // add debug printing, and handle redirection and pipelines, as
    // explained in the handout.
    //
    // For now, ret will be set to zero; once you implement command handling,
    // ret should be set to the return from the command.
    ret = 0;

    // Do NOT change this if/printf - it is used by the autograder.
    if (ret) {
      dprintf(1, "Failed to run command - error %d\n", ret);
    }
  }

  restore_terminal_settings();

  // Only return a non-zero value from main() if the shell itself
  // has a bug.  Do not use this to indicate a failed command.
  return 0;
}
