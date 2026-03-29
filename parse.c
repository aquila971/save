/* tsh: Tiny SHell
 *
 * This module implements command parsing, following the grammar
 * in the assignment handout.
 */

// StudentID: 202201544

#include "tsh.h"
#include <sys/types.h>
#include <errno.h>
/* This function returns one line from input_fd
 *
 * buf is populated with the contents, including the newline, and
 *      including a null terminator.  Must point to a buffer
 *      allocated by the caller, and may not be NULL.
 *
 * size is the size of *buf
 *
 * echo controls whether the (non-control) characters read are printed
 *      on output_fd.  If echo is false, output_fd is ignored.
 *
 * ctl is a pointer to a character.  If a control character (e.g., the
 *     up/down arrow, or EOF) is encountered, write it into ctl and
 *     return, without necessarily hitting a newline character.  The
 *     characters read up to that point (excluding the control
 *     character) are still returned in buf.
 *
 * Return value: the length of the string (not counting the null terminator)
 *               Can return zero.  Differentiate end of file by
 *               checking whether the *ctl value is set to EOF_CODE.
 *               a negative value indicates an error (e.g., -errno)
 */
int read_one_line(int input_fd, char *buf, size_t size, bool echo,
                  int output_fd, char *ctl) {
  int count, rv;
  // pointer to next place in buf to store a character
  char *cursor;
  // the last character that was written into cmd
  char last_char;

  assert(buf);

  /*
   * We want to continue reading characters until:
   *   - read() fails (rv will become 0) OR
   *   - count == MAX_INPUT-1 (we have no buffer space left) OR
   *   - last_char was '\n'
   * so we continue the loop while:
   *   rv is nonzero AND count < MAX_INPUT - 1 AND last_char != '\n'
   *
   * On every iteration, we:
   *   - increment cursor to advance to the next char in buf
   *   - increment count to indicate we've stored another char in buf
   *     (this is done during the loop termination check with "++count")
   *
   * To make the termination check work as intended, the loop starts by:
   *   - setting rv = 1 (so it's initially nonzero)
   *   - setting count = 0 (we've read no characters yet)
   *   - setting cursor = buf (cursor at start of the buffer)
   *   - setting last_char = 1 (so it's initially not '\n')
   *
   * In summary:
   *   - START:
   *      set rv = 1, count = 0, cursor = buf, last_char = 1
   *   - CONTINUE WHILE:
   *      rv (is nonzero) && count < MAX_INPUT - 1 && last_char != '\n'
   *   - UPDATE PER ITERATION:
   *      increment count and cursor
   */
  for (rv = 1, count = 0, cursor = buf, last_char = 1;
       rv && (last_char != '\n') && (++count < (size - 1)); cursor++) {

    // read one character
    // file descriptor 0 -> reading from stdin
    // writing this one character to cursor (current place in buf)
    rv = read(input_fd, &last_char, 1);

    // Unify EOF handling for file and tty handles
    if (rv == 0) {
      count++;
      last_char = EOF_CODE;
    }

    // Escape sequence; these will not be saved in our buffer.
    if (last_char == '\033') {
      count--;

      // read new char, expecting [
      rv = read(input_fd, &last_char, 1);
      assert(last_char == '[');

      // read new char
      rv = read(input_fd, &last_char, 1);
      *cursor = '\0';
      if (ctl) {
        *ctl = last_char;
        break;
      } else {
        cursor--;
      }
    } else if (last_char == EOF_CODE) {
      count--;
      if (ctl) {
        *ctl = last_char;
      }
      break;
    } else {
      // Replace a newline with a zero
      if (last_char != '\n') {
        *cursor = last_char;
      } else {
        count--;
        *cursor = '\0';
      }
      if (echo) {
        // Echo the character
        write(output_fd, &last_char, 1);
      }
    }
  }

  // null terminate buffer (so that it will print correctly)
  *cursor = '\0';

  // Deal with an error from the read call
  if (!rv) {
    count = -errno;
  }
  return count;
}

/* Parse one line of input.
 *
 * This function should populate a two-dimensional array of commands
 * and tokens.  The array itself should be pre-allocated by the
 * caller.
 *
 * The first level of the array is each stage in a pipeline, at most
 * MAX_PIPELINE long. The second level of the array is each argument to a given
 * command, at most MAX_ARGS entries. In each command buffer, the entry after
 * the last valid entry should be NULL. After the last valid pipeline buffer,
 * there should be one command entry with just a NULL.
 *
 * For instance, a simple command like "cd" should parse as:
 *  commands[0] = ["cd", '\0']
 *  commands[1] = ['\0']
 *
 * The first "special" character to consider is the vertical bar, or "pipe"
 * ('|'). This splits a single line into multiple sub-commands that form the
 * pipeline. We will implement pipelines in lab 2, but for now, just use this
 * character to delimit commands.
 *
 * For instance, the command: "ls | grep foo\n" should be broken into:
 *
 * commands[0] = ["ls", '\0']
 * commands[1] = ["grep", "foo", '\0']
 * commands[2] = ['\0']
 *
 * Hint: Make sure to remove the newline at the end
 *
 * Hint: Make sure the implementation is robust to extra whitespace, like: "grep
 * foo" should still be parsed as:
 *
 * commands[0] = ["grep", "foo", '\0']
 * commands[1] = ['\0']
 *
 * This function should ignore anything after the '#' character, as
 * this is a comment.
 *
 * Finally, the command should identify file redirection characters ('<' and
 * '>'). The string right after these tokens should be returned using the
 * special output parameters "infile" and "outfile".  You can assume there is at
 * most one '<' and one
 * '>' character in the entire inbuf.
 *
 * For example, in input: "ls > out.txt", the return should be:
 *   commands[0] = ["ls", '\0']
 *   commands[1] = ['\0']
 *   outfile = "out.txt"
 *
 * Hint: Be sure your implementation is robust to arbitrary (or no) space before
 * or after the '<' or '>' characters.  For instance, "ls>out.txt" and "ls >
 * out.txt" are both syntactically valid, and should parse identically to "ls >
 * out.txt". Similarly, "ls|grep foo" is also syntactically valid.
 *
 * inbuf: a NULL-terminated buffer of input.
 *        This buffer may be changed by the function
 *        (e.g., changing some characters to \0).
 *
 * length: the length of the string in inbuf.  Should be
 *         less than the size of inbuf.
 *
 * commands: a two-dimensional array of character pointers, allocated by the
 * caller, which this function populates.
 *
 * return value: Number of entries populated in commands (1+, not counting the
 * NULL), or -errno on failure.
 *
 *               In the case of a line with no actual commands (e.g.,
 *               a line with just comments), return 0.
 */
int parse_line(char *inbuf, size_t length,
               char *commands[MAX_PIPELINE][MAX_ARGS], char **infile,
               char **outfile) {

  // Lab 1: Your code here
  int stage = 0, argc = 0;
  char *p = inbuf;

  *infile = NULL;
  *outfile = NULL;

  for(int i = 0; i< MAX_PIPELINE;i++){
    for(int j = 0; j< MAX_ARGS; j++){
      commands[i][j] = NULL;
    }
  }

  while(*p){
    while(*p == ' ' || *p == '\t' || *p == '\n'){
      *p = '\0';
      p++;
    }

    if(*p == '\0' || *p == '#'){
      break;
    }

    if (*p == '|'){
      *p = '\0';
      commands[stage][argc] = NULL;
      stage++;
      if(stage >=MAX_PIPELINE -1) return -E2BIG;
      argc = 0;
      p++;
      continue;
    }

    if(*p == '<' || *p == '>'){
      char redir = *p;
      *p = '\0';
      p++;

      while(*p == ' ' || *p == '\t' || *p == '\n'){
        *p = '\0';
        p++;
      }

      if(*p == '\0' || *p == '#' || *p == '|' || *p == '<' || *p == '>')
        return -EINVAL;

      char *fname = p;

      while (*p&&*p != ' ' && *p != '\t' && *p != '\n' && *p != '|' && 
*p !='<' && *p != '>' && *p != '#'){
        p++;
      }

      if(*p == '#') {
        *p = '\0';
      }
      else if (*p != '\0'){
        char saved = *p;
        *p = '\0';
        if(saved =='|' || saved == '<'|| saved == '>'){
          }
        else{
          p++;
        }
      }

      if(redir =='<')
        *infile =fname;
      else
        *outfile = fname;

      continue;
    }

    if(argc>=MAX_ARGS -1) return -E2BIG;
    commands[stage][argc++] = p;

    while(*p && *p != ' ' && *p != '\t' && *p != '\n' && *p != '|' &&
 *p != '<' && *p != '>' && *p != '#'){
      p++;
    }

    if(*p == '#'){
      *p = '\0';
      break;
    }

    if(*p == '|' || *p == '<' || *p == '>'){
      continue;
    }

    if(*p != '\0'){
      *p = '\0';
      p++;
    }
  }
  if(argc == 0 && stage == 0){
    commands[0][0] = NULL;
    return 0;
  }

  commands[stage][argc] = NULL;
  commands[stage+1][0] = NULL;
  return stage+1;
  return -ENOSYS;
}
