/* tsh: Tiny SHell */

/* Helper routines for managing the terminal environment
 * Do not change this file.
 */
#include "tsh.h"
#include <termios.h>

struct termios orig_termios;

void save_terminal_settings() {
  tcgetattr(STDIN_FILENO, &orig_termios);
  struct termios new_termios = orig_termios;

  // Disable "canonical mode" (buffering of input)
  new_termios.c_lflag &= ~(ICANON | ECHO);

  // Apply new settings
  tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);
}

void restore_terminal_settings() {
  tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios);
}
