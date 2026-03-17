/* tsh: Tiny SHell
 *
 * This file is a test harness for the lab 1
 * parser.  It takes in commands from standard in,
 * passes them to the parser, and outputs the parsed
 * version in a standardized format for unit testing.
 *
 * Do not change this file.
 */
#include "tsh.h"

int main(int argc, char **argv, char **envp) {

  save_terminal_settings();

  // flag that the program should end
  bool finished = 0;
  // buffer to hold current command
  int ret = 0;

  do {
    int length;
    char cmd[MAX_INPUT];
    // Get a pointer to cmd that type-checks with char *
    char *buf = &cmd[0];
    char *parsed_commands[MAX_PIPELINE][MAX_ARGS];
    char *infile = NULL;
    char *outfile = NULL;
    char ctl_char;

    // Reset memory from the last iteration
    for (int i = 0; i < MAX_PIPELINE; i++) {
      for (int j = 0; j < MAX_ARGS; j++) {
        parsed_commands[i][j] = NULL;
      }
    }

    memset(cmd, 0, MAX_INPUT);

    // Read a line of input
    length = read_one_line(0, buf, MAX_INPUT, false, 1, &ctl_char);

    if (ctl_char == EOF_CODE) {
      finished = true;
      break;
    }

    if (length == 0) {
      continue;
    }

    if (length < 0) {
      ret = length;
      break;
    }

    // Pass it to the parser
    ret = parse_line(buf, length, parsed_commands, &infile, &outfile);

    if (ret == -ENOSYS) {
      dprintf(1, "parse_line (probably) not implemented.  Giving up.\n");
      break;
    } else if (ret < 0) {
      dprintf(1, "parse_line failed (%d), exiting\n", ret);
      break;
    }

    // Pretty print everything
    for (int i = 0; parsed_commands[i][0]; i++) {
      dprintf(1, "Pipeline Stage %d: ", i);
      for (int j = 0; parsed_commands[i][j]; j++) {
        dprintf(1, "[%s] ", parsed_commands[i][j]);
      }
      dprintf(1, "\n");
    }
    if (infile) {
      dprintf(1, "Input redirection to file [%s]\n", infile);
    }
    if (outfile) {
      dprintf(1, "Output redirection to file [%s]\n", outfile);
    }

    // If any commands are built-in commands, execute them.
    // Otherwise, we will handle this in lab 2
    for (int i = 0; parsed_commands[i][0]; i++) {
      int rv;
      if (handle_builtin(parsed_commands[i], 0, 1, -1, &rv)) {
        dprintf(1, "Command [%s] is a built-in, returned %d.\n",
               parsed_commands[i][0], rv);
      } else {
        dprintf(1, "Command [%s] is not a built-in.\n", parsed_commands[i][0]);
      }
    }

  } while (!finished);

  restore_terminal_settings();

  return ret;
}
