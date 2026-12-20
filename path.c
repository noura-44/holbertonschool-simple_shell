#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "shell.h"

/**
 * get_path - find the PATH value in the environment
 * @env: environment variables
 *
 * Return: pointer to the value after "PATH=", or NULL
 */
static char *get_path(char **env)
{
int i;

for (i = 0; env[i] != NULL; i++)
{
if (strncmp(env[i], "PATH=", 5) == 0)
return (env[i] + 5);
}
return (NULL);
}

/**
 * build_path - join a directory and a command
 * @dir: directory
 * @cmd: command name
 *
 * Return: newly allocated "dir/cmd", or NULL
 */
static char *build_path(char *dir, char *cmd)
{
char *full;

full = malloc(strlen(dir) + strlen(cmd) + 2);
if (full == NULL)
return (NULL);
strcpy(full, dir);
strcat(full, "/");
strcat(full, cmd);
return (full);
}

/**
 * find_command - locate an executable command
 * @cmd: command name
 * @env: environment variables
 *
 * Return: allocated full path (caller frees), or NULL if not found
 */
char *find_command(char *cmd, char **env)
{
char *path, *copy, *dir, *full;

if (strchr(cmd, '/') != NULL)
{
if (access(cmd, X_OK) != 0)
return (NULL);
full = malloc(strlen(cmd) + 1);
if (full != NULL)
strcpy(full, cmd);
return (full);
}
path = get_path(env);
if (path == NULL)
return (NULL);
copy = malloc(strlen(path) + 1);
if (copy == NULL)
return (NULL);
strcpy(copy, path);
for (dir = strtok(copy, ":"); dir != NULL; dir = strtok(NULL, ":"))
{
full = build_path(dir, cmd);
if (full != NULL && access(full, X_OK) == 0)
{
free(copy);
return (full);
}
free(full);
}
free(copy);
return (NULL);
}

/**
 * print_env - print the environment
 * @env: environment variables
 *
 * Return: 0
 */
int print_env(char **env)
{
int i;

for (i = 0; env[i] != NULL; i++)
printf("%s\n", env[i]);
return (0);
}
