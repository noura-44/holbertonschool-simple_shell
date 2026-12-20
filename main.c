
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "shell.h"

/**
 * main - Entry point for simple shell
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

		line[strcspn(line, "\n")] = '\0';

		if (line[0] == '\0')
			continue;

		status = run_command(line, argv[0], env);
	}

	free(line);
	return (status);
}

