/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_path_resolver.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 14:12:51 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/15 17:11:08 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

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
		return (std_error("cmd_path_resolver.c/42", MEM_FAIL), NULL);
	new_cmd = ft_strjoin(dir_slash, cmd_name);
	if (!new_cmd)
		std_error("cmd_path_resolver.c/45", MEM_FAIL);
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
	while (env_paths[path] && cmd_name && *cmd_name)
	{
		new_cmd = build_command_path(env_paths[path], cmd_name);
		if (!new_cmd)
			break ;
		if (access(new_cmd, F_OK) == 0)
			return (new_cmd);
		free(new_cmd);
		path++;
	}
	ft_putstr_fd(cmd_name, STDERR_FILENO);
	ft_putstr_fd(": command not found\n", STDERR_FILENO);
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
		std_error("cmd_path_resolver.c/116", MEM_FAIL);
	return (env_paths);
}

/**
 * @brief Validates and resolves a command path in the working directory.
 *
 * Checks if the given command is accessible in the current working
 * directory or as an absolute/relative path. The function performs
 * several validation steps: verifies the command is not a directory
 * (unless it ends with '/'), checks file existence, and validates
 * execute permissions before duplicating the path.
 *
 * @param cmd_path Pointer to a string pointer that will store the
 *                 resolved command path if successful. Must not be NULL.
 * @param command The command string to validate. Can be an absolute path,
 *                relative path, or command name.
 *
 * @return SUCCESS if the command is found and executable, ERROR_DIR if
 *         the command is a directory, ERROR_PERMS_DENIED if the file
 *         exists but is not executable, ERROR_CMD_NOT_FOUND if the
 *         command does not exist, or ERROR on invalid input.
 *
 * @note If successful, the caller is responsible for freeing the string
 *       stored in cmd_path using free().
 * @warning Function outputs error messages to stderr for various failure
 *          conditions using custom error functions.
 */
static int	check_work_dir(char **cmd_path, char *command)
{
	DIR		*tmp_dir;
	char	*new_cmd_path;

	if (!command)
		return (ERROR);
	if (command[ft_strlen(command) - 1] == '/')
	{
		tmp_dir = opendir((const char *)command);
		if (!tmp_dir)
			return (custom_perror(command, NULL, ERROR_DIR));
		closedir(tmp_dir);
		return (custom_error(command, "Is a directory", ERROR_DIR));
	}
	if (access(command, F_OK) == 0)
	{
		if (access(command, X_OK) != 0)
			return (custom_perror(NULL, command, ERROR_PERMS_DENIED));
		new_cmd_path = ft_strdup(command);
		if (!new_cmd_path)
			return (std_error("cmd_path_resolver.c/165", MEM_FAIL));
		*cmd_path = new_cmd_path;
		return (SUCCESS);
	}
	return (custom_perror(NULL, command, ERROR_CMD_NOT_FOUND));
}

/**
 * @brief Resolves the full path to an executable command.
 *
 * Determines the complete path to a command by first checking if it
 * contains a slash character (indicating a relative or absolute path),
 * then searching through PATH environment directories if needed. The
 * function handles both explicit paths and commands that need to be
 * found in the system PATH.
 *
 * @param path Pointer to a string pointer that will store the resolved
 *             command path if successful. Must not be NULL.
 * @param command Array of command arguments where command[0] is the
 *                command name or path to resolve. Must not be NULL and
 *                must contain at least one element.
 * @param env NULL-terminated array of environment variables. Must not
 *            be NULL.
 *
 * @return SUCCESS if the command path is successfully resolved,
 *         ERROR_CMD_NOT_FOUND if the command is not found in any
 *         searched location, ERROR_DIR if the command is a directory,
 *         ERROR_PERMS_DENIED if the command exists but is not
 *         executable, or ERROR on invalid input parameters.
 *
 * @note If successful, the caller is responsible for freeing the string
 *       stored in path using free().
 * @note The function first checks if the command contains a '/' character
 *       to determine if it's a path-based command or needs PATH lookup.
 */
int	get_cmd_path(char **path, char **command, char **env)
{
	char	**env_paths;

	if (!path || !command || !*command || !env)
		return (ERROR);
	if (ft_strchr(command[0], '/'))
		return (check_work_dir(path, command[0]));
	env_paths = extract_path_directories(env);
	if (!env_paths)
		return (check_work_dir(path, command[0]));
	*path = find_executable_path(env_paths, command[0]);
	free_pointer_array((void **)env_paths);
	if (!*path)
		return (ERROR_CMD_NOT_FOUND);
	return (SUCCESS);
}
