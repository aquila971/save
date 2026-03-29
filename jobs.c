/* vim: set ts=2 sw=2 et tw=78 fo=cqt wm=0: */

/* tsh: Tiny SHell
 *
 * This file implements functions related to launching
 * jobs and job control.
 */

// StudentID: 202201544

#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <string.h>
#include "tsh.h"

static char **path_table;

/* Initialize the table of PATH prefixes.
 *
 * Split the result on the parenteses, and
 * remove any trailing '/' characters.
 * The last entry should be a NULL character.
 *
 * For instance, if one's PATH environment variable is:
 *  /bin:/sbin///
 *
 * Then path_table should be:
 *  path_table[0] = "/bin"
 *  path_table[1] = "/sbin"
 *  path_table[2] = '\0'
 *
 * Hint: take a look at getenv().  If you use getenv, do NOT
 *       modify the resulting string directly, but use
 *       malloc() or another function to allocate space and copy.
 *
 * Returns 0 on success, -errno on failure.
 */
int init_path(void) {
  /* Lab 1: Your code here */
  char *env = getenv("PATH");
  char *copy;
  char *token;
  int count = 0;
  int i;

  if (env == NULL){
    path_table = malloc(sizeof(char *));
    if(path_table == NULL) return -1;
    path_table[0] = NULL;
    return 0;
  }

  copy = malloc(strlen(env)+1);
  if (copy == NULL) return -1;
  strcpy(copy, env);

  for (i = 0; copy[i] != '\0'; i++){
    if (copy[i] == ':')
        count++;
  }
  count++;

  path_table = malloc((count+1) * sizeof(char *));
  if (path_table == NULL){
      free(copy);
      return -1;
  }

  i = 0;
  token = strtok(copy, ":");
  while(token !=NULL){
    int len = strlen(token);
  
    while (len>1&& token[len - 1] == '/'){
      token[len - 1] = '\0';
      len--;
    }

    path_table[i] = malloc(strlen(token) + 1);
    if (path_table[i] == NULL){
        free(copy);
        return -1;
    }

    strcpy(path_table[i], token);
    i++;
    token = strtok(NULL, ":");
  }

  path_table[i] = NULL;
  free(copy);

  return 0;
}



/* Debug helper function that just prints
 * the path table out on file descriptor fd
 */
void print_path_table(int fd) {
  if (path_table == NULL) {
    dprintf(fd, "XXXXXXX Path Table Not Initialized XXXXX\n");
    return;
  }

  dprintf(fd, "===== Begin Path Table =====\n");
  for (int i = 0; path_table[i]; i++) {
    dprintf(fd, "Prefix %2d: [%s]\n", i, path_table[i]);
  }
  dprintf(fd, "===== End Path Table =====\n");
}
