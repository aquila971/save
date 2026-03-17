/* tsh: Tiny SHell
 *
 * This file is a test harness for the
 * PATH table.  It just parses the PATH environment
 * variable and pretty-prints the table contents.
 *
 * Do not change this file.
 */

#include "tsh.h"

int main() {
  int rv = init_path();

  if (rv) {
    dprintf(1, "Problem setting up the path table - %d.\n", rv);
    return rv;
  }

  print_path_table(1);

  return rv;
}
