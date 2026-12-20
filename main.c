#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "shell.h"

/**
 * main - Entry point for the simple shell
 * @argc: Number of arguments
 * @argv: Argument vector
 * @env: Environment variables
 *
 * Return: Exit status
 */
int main(int argc, char **argv, char **env)
{
char *line = NULL;
size_t len = 0;
int status = 0;
int last = 0;

(void)argc;

while (1)
{
if (isatty(STDIN_FILENO))
{
printf("#cisfun$ ");
fflush(stdout);
}

if (getline(&line, &len, stdin) == -1)
break;

status = run_command(line, argv[0], env);
if (status == -1)
{
status = last;
break;
}
last = status;
}

free(line);
return (status);
}
