/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_path_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/22 19:23:44 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/22 19:28:07 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Constructs a full command path by joining directory and command name.
 *
 * This function creates a complete file path by concatenating the provided
 * directory path with a slash separator and the command name. The resulting
 * path is tracked for memory management purposes.
 *
 * @param dir The directory path where the command should be located.
 * @param cmd_name The name of the command to be appended to the directory.
 *
 * @return A newly allocated string containing the full command path, or NULL
 *         if memory allocation fails.
 *
 * @note The returned string is tracked and should be freed using w_free().
 * @note The intermediate dir_slash string is automatically freed within
 *       the function.
 */
char	*build_command_path(char *dir, char *cmd_name)
{
	char	*dir_slash;
	char	*new_cmd;

	dir_slash = track(ft_strjoin(dir, "/"));
	if (!dir_slash)
		return (NULL);
	new_cmd = track(ft_strjoin(dir_slash, cmd_name));
	w_free(dir_slash);
	return (new_cmd);
}

/**
 * @brief Checks if the given command path represents a directory.
 *
 * This function attempts to open the specified path as a directory to
 * determine whether it is a valid directory path rather than a regular
 * file or executable.
 *
 * @param command The file path to be checked for directory status.
 *
 * @return true if the path represents a directory that can be opened,
 *         false otherwise.
 *
 * @note The directory is properly closed after the check if successfully
 *       opened.
 */
bool	is_path_dir(char *command)
{
	DIR	*tmp_dir;

	tmp_dir = opendir((const char *)command);
	if (!tmp_dir)
		return (false);
	closedir(tmp_dir);
	return (true);
}

/**
 * @brief Determines appropriate error code based on command access failure.
 *
 * This function analyzes the current errno value and generates appropriate
 * error messages and return codes for command execution failures. It
 * handles different types of access errors including directory access
 * and file not found scenarios.
 *
 * @param command The command name that failed to be accessed, used for
 *                error message generation.
 *
 * @return CMD_NOT_FOUND if the command file does not exist (ENOENT),
 *         CMD_NOT_EXECUTABLE for other access permission errors.
 *
 * @note Prints appropriate error messages to stderr based on errno value.
 * @note Uses custom_error() for directory-related errors and
 *       custom_perror() for other system errors.
 */
int	get_error_code(char *command)
{
	if (errno == SUCCESS)
		custom_error(command, "Is a directory");
	else
		custom_perror(command, NULL);
	if (errno == ENOENT)
		return (CMD_NOT_FOUND);
	return (CMD_NOT_EXECUTABLE);
}

/**
 * @brief Validates command accessibility in the current working directory.
 *
 * This function checks if a command (typically containing path separators)
 * exists and is executable in the current working directory or as an
 * absolute path. It performs comprehensive access checks and sets up
 * the command path if successful.
 *
 * @param cmd_path Pointer to string pointer where the resolved command
 *                 path will be stored if successful.
 * @param command The command string to be validated and resolved.
 *
 * @return SUCCESS if the command is found and executable,
 *         CMD_NOT_FOUND if the command file does not exist,
 *         CMD_NOT_EXECUTABLE if the command exists but is not executable,
 *         ERROR if the command parameter is NULL or memory allocation fails.
 *
 * @note The cmd_path is only modified if the function returns SUCCESS.
 * @note The allocated command path string is tracked for memory management.
 */
int	check_working_directory(char **cmd_path, char *command)
{
	char	*new_cmd_path;

	if (!command)
		return (ERROR);
	if (access(command, F_OK) == 0)
	{
		if (is_path_dir(command))
			return (get_error_code(command));
		if (access(command, X_OK) != 0)
		{
			return (get_error_code(command));
		}
		new_cmd_path = track(ft_strdup(command));
		if (!new_cmd_path)
			return (ERROR);
		*cmd_path = new_cmd_path;
		return (SUCCESS);
	}
	return (get_error_code(command));
}
