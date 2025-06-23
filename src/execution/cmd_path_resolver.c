/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_path_resolver.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 14:12:51 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/22 19:28:06 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Searches for an executable command in the provided PATH directories.
 *
 * This function iterates through an array of directory paths (typically
 * from the PATH environment variable) to locate an executable file with
 * the specified command name. It constructs potential paths and checks
 * for file existence and executability.
 *
 * @param env_paths An array of directory path strings to search through.
 * @param cmd_name The name of the command executable to locate.
 *
 * @return A newly allocated string containing the full path to the
 *         executable if found, or NULL if not found or on error.
 *
 * @note Prints "command not found" error message to stderr if the
 *       command cannot be located in any of the provided paths.
 * @note The returned string is tracked for memory management.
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
		if (access(new_cmd, F_OK) == 0 && !is_path_dir(cmd_name))
			return (new_cmd);
		w_free(new_cmd);
		path++;
	}
	ft_putstr_fd(cmd_name, STDERR_FILENO);
	ft_putstr_fd(": command not found\n", STDERR_FILENO);
	return (NULL);
}

/**
 * @brief Extracts directory paths from the PATH environment variable.
 *
 * This function locates the PATH environment variable within the provided
 * environment array and splits it into individual directory paths using
 * the colon separator. The resulting array contains all directories
 * where executables might be found.
 *
 * @param env The environment variables array to search for PATH.
 *
 * @return A newly allocated array of strings containing individual
 *         directory paths from PATH, or NULL if PATH is not found.
 *
 * @note The returned array is tracked for memory management.
 * @note Each directory path in the returned array excludes the "PATH="
 *       prefix.
 */
static char	**extract_path_directories(char **env)
{
	int		env_path_index;

	env_path_index = env_var_pos("PATH", (const char **)env);
	if (env_path_index == -1)
		return (NULL);
	return (track(ft_split((env[env_path_index]) + 5, ':')));
}

/**
 * @brief Resolves the full path to a command executable.
 *
 * This function determines the complete file system path to an executable
 * command by checking either the current directory (for commands with
 * path separators) or searching through the PATH environment variable
 * directories. It handles both absolute/relative paths and PATH-based
 * command resolution.
 *
 * @param path Pointer to string pointer where the resolved command path
 *             will be stored upon successful resolution.
 * @param command Array containing the command name as the first element,
 *                along with any arguments.
 * @param env The environment variables array used for PATH extraction.
 *
 * @return SUCCESS if the command path is successfully resolved,
 *         CMD_NOT_FOUND if the command cannot be located,
 *         CMD_NOT_EXECUTABLE if the command exists but cannot be executed,
 *         ERROR if any input parameters are invalid.
 *
 * @note Commands containing '/' are treated as direct paths and checked
 *       in the working directory context.
 * @note Commands without '/' are searched through PATH directories.
 * @note The path parameter is only modified upon successful resolution.
 */
int	get_cmd_path(char **path, char **command, char **env)
{
	char	**env_paths;

	if (!path || !command || !*command || !env)
		return (ERROR);
	if (ft_strchr(command[0], '/'))
		return (check_working_directory(path, command[0]));
	env_paths = extract_path_directories(env);
	if (!env_paths)
		return (check_working_directory(path, command[0]));
	*path = find_executable_path(env_paths, command[0]);
	free_pointer_array((void **)env_paths);
	if (!*path)
		return (CMD_NOT_FOUND);
	return (SUCCESS);
}
