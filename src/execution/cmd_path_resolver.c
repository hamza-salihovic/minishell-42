/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_path_resolver.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 14:12:51 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/27 16:14:33 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/execution.h"

/**
 * @brief Builds a full path to an executable command.
 *
 * Concatenates a directory path with a command name, separated by a forward
 * slash, to create a full path to the executable. The function first joins
 * the directory with a slash, then joins that result with the command name
 * to form the complete path.
 *
 * @param dir The directory path string. Must be a valid null-terminated
 *            string.
 * @param cmd_name The command name string. Must be a valid null-terminated
 *                 string.
 *
 * @return A newly allocated string containing the full command path, or NULL
 *         if memory allocation fails
 *
 * @note Caller is responsible for freeing the returned string using free().
 * @warning Function will output error message to stderr if memory allocation
 *          fails.
 */
static char	*build_command_path(char *dir, char *cmd_name)
{
	char	*dir_slash;
	char	*new_cmd;

	dir_slash = ft_strjoin(dir, "/");
	if (!dir_slash)
		return (std_error("execution: cmd_path_resolver.c/35", MEM_FAIL), NULL);
	new_cmd = ft_strjoin(dir_slash, cmd_name);
	if (!new_cmd)
		std_error("execution: cmd_path_resolver.c/38", MEM_FAIL);
	free(dir_slash);
	return (new_cmd);
}

/**
 * @brief Searches for an executable file in PATH directories.
 *
 * Iterates through each directory in env_paths and attempts to construct and
 * check for the existence of the command in each location using access().
 * Returns the first valid executable path found, or NULL if the command is
 * not found in any directory.
 *
 * @param env_paths NULL-terminated array of directory paths to search
 * @param cmd_name The command name to look for
 *
 * @return A newly allocated string with the full path to the executable, or
 *         NULL if the command is not found or on memory allocation failure
 *
 * @note Outputs an error message if the command is not found in any PATH
 *       directory.
 * @note Caller is responsible for freeing the returned string using free().
 */
static char	*find_executable_path(char **env_paths, char *cmd_name)
{
	int		path;
	char	*new_cmd;

	path = 0;
	while (env_paths[path])
	{
		new_cmd = build_command_path(env_paths[path], cmd_name);
		if (!new_cmd)
			break ;
		if (access(new_cmd, F_OK) == 0)
			return (new_cmd);
		free(new_cmd);
		path++;
	}
	custom_error("execution: command not found", cmd_name, 0);
	return (NULL);
}

/**
 * @brief Extracts and parses PATH directories from the environment.
 *
 * Locates the PATH variable in the environment array and splits it into
 * individual directory paths delimited by colons. The function searches
 * through the environment variables to find the PATH entry and then
 * parses it into separate directory strings.
 *
 * @param env NULL-terminated array of environment variables in the form
 *            "NAME=VALUE"
 *
 * @return A newly allocated array of path strings, or NULL if the PATH
 *         variable is not found or on memory allocation failure
 *
 * @note Caller is responsible for freeing the returned array and its
 *       contents using free_pointer_array().
 */
static char	**extract_path_directories(char **env)
{
	int		env_path_index;
	char	**env_paths;

	env_path_index = env_var_pos("PATH", (const char **)env);
	if (env_path_index == -1)
		return (NULL);
	env_paths = ft_split((env[env_path_index]) + 5, ':');
	if (!env_paths)
		std_error("execution: cmd_path_resolver.c/99", MEM_FAIL);
	return (env_paths);
}

/**
 * @brief Resolves the full path to a command executable.
 *
 * This function determines the full path to a command executable based on
 * its name. If the command contains a slash, it is treated as a relative
 * or absolute path and checked for existence. Otherwise, the function
 * searches for the command in the directories listed in the PATH
 * environment variable.
 *
 * @param command NULL-terminated array of command arguments where command[0]
 *                is the command name
 * @param env NULL-terminated array of environment variables
 *
 * @return Newly allocated string containing the full path to the command,
 *         or NULL if the command is not found or on error
 *
 * @note Prints appropriate error messages if the command is not found or
 *       cannot be accessed.
 * @note Caller is responsible for freeing the returned string using free().
 */
char	*get_cmd_path(char **command, char **env)
{
	char	**env_paths;
	char	*cmd_path;

	if (!command || !*command || !env)
		return (NULL);
	cmd_path = NULL;
	if (ft_strchr(command[0], '/'))
	{
		if (access(command[0], F_OK) == 0)
		{
			cmd_path = ft_strdup(command[0]);
			if (!cmd_path)
				std_error("execution: cmd_path_resolver.c/135", MEM_FAIL);
			return (cmd_path);
		}
		return (custom_perror("execution", command[0], 0), NULL);
	}
	env_paths = extract_path_directories(env);
	if (!env_paths)
		return (NULL);
	cmd_path = find_executable_path(env_paths, command[0]);
	free_pointer_array((void **)env_paths);
	return (cmd_path);
}
