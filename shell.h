
#ifndef SHELL_H
#define SHELL_H

int run_command(char *line, char *program, char **env);
int execute_command(char **args, char *program, char **env);

#endif

