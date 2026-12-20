#ifndef SHELL_H
#define SHELL_H

int run_command(char *line, char *program, char **env);
int execute_command(char **args, char *program, char **env);
char *find_command(char *cmd, char **env);

int print_env(char **env);

#endif
