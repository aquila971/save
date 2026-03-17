/* vim: set ts=4 sw=4 et tw=78 fo=cqt wm=0: */
#ifndef TSH_H
#define TSH_H

/* Do not change this file */

#include <assert.h>
#include <dirent.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

// Assume a pipeline will never be longer than 31 stages (+NULL)
#define MAX_PIPELINE 32

// Assume any individual command will not have more than 15 arguments (+NULL)
#define MAX_ARGS 16

// define MAX_INPUT if not defined on this platform
#ifndef MAX_INPUT
#define MAX_INPUT 255
#endif

// Disallow exec*p* variants, lest we spoil the fun
// And disallow printf in favor of dprintf
#pragma GCC poison execlp execvp execvpe printf

// Helper functions

// In parse.c:
int read_one_line(int input_fd, char *buf, size_t size, bool echo,
                  int output_fd, char *ctl);
int parse_line(char *inbuf, size_t length,
               char *commands[MAX_PIPELINE][MAX_ARGS], char **infile,
               char **outfile);

// In builtin.c:
int init_cwd(void);
int handle_builtin(char *args[MAX_ARGS], int stdin, int stdout, int job_id,
                   int *retval);
int print_prompt(int interactive);

// In jobs.c:
int init_path(void);
void print_path_table(int fd);
int create_job(void);
int add_kiddo(int job_id, const char *cmd, int pid, bool builtin);
int run_command(char *args[MAX_ARGS], int stdin, int stdout, int job_id);
int wait_on_job(int job_id, int *exit_code, bool debug);

// In term.c
#define UP_ARROW 'A'
#define DOWN_ARROW 'B'
#define RIGHT_ARROW 'C'
#define LEFT_ARROW 'D'
#define EOF_CODE '\4'
void save_terminal_settings(void);
void restore_terminal_settings(void);

#endif // TSH_H
