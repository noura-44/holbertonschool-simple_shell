#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "shell.h"

/**
 * run_command - Split and execute a command
 * @line: Input line
 * @program: Shell program name
 * @env: Environment variables
 *
 * Return: Command exit status
 */
int run_command(char *line, char *program, char **env)
{
char *args[64];
char *token;
int i = 0;

token = strtok(line, " \t\r\n");
while (token != NULL && i < 63)
{
args[i++] = token;
token = strtok(NULL, " \t\r\n");
}

if (i == 0)
return (0);

args[i] = NULL;
if (strcmp(args[0], "exit") == 0)
		return (-1);
	if (strcmp(args[0], "env") == 0)
		return (print_env(env));
	return (execute_command(args, program, env));
}

/**
 * execute_command - Execute a program in a child process
 * @args: Command arguments
 * @program: Shell program name
 * @env: Environment variables
 *
 * Return: Exit status
 */
int execute_command(char **args, char *program, char **env)
{
pid_t pid;
int status;
char *full;

full = find_command(args[0], env);
if (full == NULL)
{
fprintf(stderr, "%s: 1: %s: not found\n", program, args[0]);
return (127);
}
pid = fork();
if (pid == -1)
{
free(full);
perror(program);
return (1);
}
if (pid == 0)
{
execve(full, args, env);
perror(program);
_exit(127);
}
free(full);
if (waitpid(pid, &status, 0) == -1)
{
perror(program);
return (1);
}
if (WIFEXITED(status))
return (WEXITSTATUS(status));
return (1);
}
