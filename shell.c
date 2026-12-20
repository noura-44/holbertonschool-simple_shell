
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "shell.h"

/**
 * run_command - Execute a command in a child process
 * @command: Command path
 * @program: Shell program name
 * @env: Environment variables
 *
 * Return: Exit status
 */
int run_command(char *command, char *program, char **env)
{
	pid_t pid;
	int status;
	char *args[2];

	args[0] = command;
	args[1] = NULL;

	pid = fork();
	if (pid == -1)
	{
		perror(program);
		return (1);
	}

	if (pid == 0)
	{
		execve(command, args, env);
		perror(program);
		_exit(127);
	}

	if (waitpid(pid, &status, 0) == -1)
	{
		perror(program);
		return (1);
	}

	if (WIFEXITED(status))
		return (WEXITSTATUS(status));

	return (1);
}

