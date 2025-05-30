/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_single_builtin.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/22 13:50:03 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/27 16:23:05 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Saves the current standard input and output file descriptors.
 *
 * Duplicates STDIN_FILENO and STDOUT_FILENO to preserve their original state
 * before any redirection operations. This allows restoration of standard
 * streams after command execution. The duplicated file descriptors are
 * stored in the provided pointers.
 *
 * @param saved_stdin Pointer to store the duplicated stdin file descriptor
 * @param saved_stdout Pointer to store the duplicated stdout file descriptor
 *
 * @return SUCCESS on success, ERROR on error with descriptive
 *         error message
 *
 * @note The saved file descriptors must be closed after use to prevent
 *       file descriptor leaks.
 */
static int	setup_fds(int *saved_stdin, int *saved_stdout)
{
	*saved_stdin = dup(STDIN_FILENO);
	if (*saved_stdin == -1)
	{
		custom_perror("execution", "fd duplication", 0);
		return (ERROR);
	}
	*saved_stdout = dup(STDOUT_FILENO);
	if (*saved_stdout == -1)
	{
		custom_perror("execution", "fd duplication", 0);
		return (ERROR);
	}
	return (SUCCESS);
}

/**
 * @brief Restores standard input and output to their original state.
 *
 * Redirects standard input and output back to their original file
 * descriptors that were saved by setup_fds(). Closes the saved descriptors
 * after restoration to prevent file descriptor leaks. This function
 * effectively undoes any redirections that may have been applied.
 *
 * @param saved_stdin Pointer to the saved stdin file descriptor
 * @param saved_stdout Pointer to the saved stdout file descriptor
 *
 * @return SUCCESS on success, ERROR on error with descriptive
 *         error message
 *
 * @note Both saved file descriptors are closed regardless of success or
 *       failure to prevent leaks.
 */
static int	restore_fds(int *saved_stdin, int *saved_stdout)
{
	if (*saved_stdin != -1 && dup2(*saved_stdin, STDIN_FILENO) == -1)
		return (custom_perror("execution", "fd redirection", ERROR));
	if (*saved_stdout != -1 && dup2(*saved_stdout, STDOUT_FILENO) == -1)
		return (custom_perror("execution", "fd redirection", ERROR));
	if (better_close(saved_stdin) == ERROR)
		return (ERROR);
	if (better_close(saved_stdout) == ERROR)
		return (ERROR);
	return (SUCCESS);
}

/**
 * @brief Executes a single builtin command with proper I/O redirection.
 *
 * Handles the execution of a single builtin command within the shell.
 * Saves the current standard I/O file descriptors, applies any redirections
 * specified in the command, executes the builtin, and then restores
 * standard I/O to its original state. This ensures builtin commands can
 * handle redirections properly without affecting the main shell.
 *
 * @param command Pointer to command structure containing the builtin command
 *                and its arguments, along with redirection information
 * @param exec Pointer to executor structure containing environment and
 *             execution context
 *
 * @return Exit code of the builtin command, or EXIT_FAILURE if an error
 *         occurs during setup, redirection, or restoration
 *
 * @note Standard I/O is always restored to its original state, even if
 *       errors occur during execution.
 */
int	execute_single_builtin(t_command *command, t_executor *exec)
{
	int	saved_stdin;
	int	saved_stdout;
	int	exit_code;

	if (setup_fds(&saved_stdin, &saved_stdout) == EXIT_FAILURE)
	{
		restore_fds(&saved_stdin, &saved_stdout);
		return (EXIT_FAILURE);
	}
	if (process_redirects(command, exec) == ERROR)
	{
		restore_fds(&saved_stdin, &saved_stdout);
		return (EXIT_FAILURE);
	}
	exit_code = execute_builtin(command->args, exec);
	if (restore_fds(&saved_stdin, &saved_stdout) == EXIT_FAILURE)
		return (EXIT_FAILURE);
	return (exit_code);
}
