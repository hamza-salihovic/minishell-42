/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 18:45:28 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/23 19:49:54 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Replaces input or output file descriptors based on redirection type.
 *
 * Manages file descriptor replacement for input/output redirection
 * operations. Closes the current file descriptor using better_close() and
 * replaces it with the new one based on the type of redirection (input or
 * output) requested. Handles heredoc, input, output, and append redirections.
 *
 * @param input_fd Pointer to the input file descriptor to potentially replace
 * @param output_fd Pointer to the output file descriptor to potentially
 *                  replace
 * @param fd New file descriptor to use for replacement
 * @param type Redirection token type to determine which file descriptor to
 *             replace
 *
 * @return SUCCESS on success, ERROR on error
 *
 * @note This function will attempt to close existing descriptors before
 *       assignment to prevent file descriptor leaks.
 */
static int	replace_fd(int *input_fd, int *output_fd, int fd, t_token_type type)
{
	if (type == TOKEN_REDIR_HEREDOC || type == TOKEN_REDIR_IN)
	{
		if (better_close(input_fd) == ERROR)
			return (ERROR);
		*input_fd = fd;
	}
	else if (type == TOKEN_REDIR_OUT || type == TOKEN_REDIR_APPEND)
	{
		if (better_close(output_fd) == ERROR)
			return (ERROR);
		*output_fd = fd;
	}
	return (SUCCESS);
}

/**
 * @brief Processes redirection list and updates file descriptors accordingly.
 *
 * Iterates through the linked list of redirections, validating each one
 * and opening the corresponding files. Updates the input or output file
 * descriptors based on the redirection type. Handles all redirection
 * types including input, output, append, and heredoc redirections.
 *
 * @param input_fd Pointer to the input file descriptor to potentially
 *                 update with redirection input files
 * @param output_fd Pointer to the output file descriptor to potentially
 *                  update with redirection output files
 * @param redirects Pointer to the first redirection in the linked list to
 *                  process
 * @param exec Pointer to executor structure containing execution context
 *             and environment information
 *
 * @return SUCCESS if all redirections are processed successfully, ERROR if
 *         any redirection is invalid or file opening fails
 *
 * @note This function will stop processing at the first invalid redirection
 *       or file opening failure, returning ERROR immediately.
 */
static int	get_redir_fds(int *input_fd, int *output_fd, t_redir *redirects,
		t_executor *exec)
{
	int	fd;

	while (redirects && redirects->type != TOKEN_NONE)
	{
		if (is_invalid_redir(redirects))
			return (ERROR);
		fd = open_redir_file(redirects, exec);
		if (fd == -1)
			return (custom_perror("redirections", redirects->filename), ERROR);
		if (replace_fd(input_fd, output_fd, fd, redirects->type) == ERROR)
			return (ERROR);
		redirects = redirects->next;
	}
	return (SUCCESS);
}

/**
 * @brief Updates file descriptors based on pipe configuration.
 *
 * Sets the input file descriptor to read from the previous command's pipe
 * and output file descriptor to write to the next command's pipe if
 * applicable. Only updates file descriptors that are still at their default
 * values (standard input/output). Marks used pipe ends as -1 to prevent
 * double-closing.
 *
 * @param input_fd Pointer to the input file descriptor to potentially update
 * @param output_fd Pointer to the output file descriptor to potentially
 *                  update
 * @param exec Pointer to executor structure containing pipe information and
 *             command indexing
 *
 * @note Does nothing if no pipes exist or if file descriptors have already
 *       been redirected.
 */
static void	get_pipe_fds(int *input_fd, int *output_fd, t_executor *exec)
{
	if (!exec->pipes || !exec->pipes[0])
		return ;
	if (*input_fd <= 2 && exec->cmd_index > 0)
	{
		*input_fd = exec->pipes[exec->cmd_index - 1][PIPE_READ];
		exec->pipes[exec->cmd_index - 1][PIPE_READ] = -1;
	}
	if (*output_fd <= 2 && exec->cmd_index < exec->cmd_count - 1)
	{
		*output_fd = exec->pipes[exec->cmd_index][PIPE_WRITE];
		exec->pipes[exec->cmd_index][PIPE_WRITE] = -1;
	}
}

/**
 * @brief Closes file descriptors and pipes used during command execution.
 *
 * Closes input and output file descriptors and all pipes used by the
 * command. Maintains an exit code to track whether any closing operations
 * failed. If multiple close operations fail, will still return ERROR only
 * once, but attempts to close all resources.
 *
 * @param input_fd Pointer to the input file descriptor to close
 * @param output_fd Pointer to the output file descriptor to close
 * @param pipes Array of pipe file descriptors to close
 *
 * @return SUCCESS if all closes succeed, ERROR if any close fails
 *
 * @note Uses better_close() which handles NULL pointers and standard file
 *       descriptors safely.
 */
static int	close_fds(int *input_fd, int *output_fd, int **pipes)
{
	int	exit_code;

	exit_code = better_close(input_fd);
	if (better_close(output_fd) == ERROR)
		exit_code = ERROR;
	if (close_pipes(pipes) == ERROR)
		exit_code = ERROR;
	return (exit_code);
}

/**
 * @brief Processes all redirections for a command execution.
 *
 * Sets up all file descriptors required for command execution, handling
 * both explicit redirections and pipe connections. Duplicates the file
 * descriptors to standard input/output using dup2(). Ensures proper cleanup
 * if any operation fails during the setup process.
 *
 * @param command Pointer to the command structure containing redirection
 *                information
 * @param exec Pointer to executor structure containing command and pipe
 *             information
 *
 * @return SUCCESS on success, ERROR on error
 *
 * @note This is the main public interface for handling all redirection
 *       setup. All file descriptors are properly closed on both success
 *       and failure.
 */
int	process_redirects(t_command *command, t_executor *exec)
{
	int		input_fd;
	int		output_fd;
	t_redir	*redirects;

	input_fd = 0;
	output_fd = 1;
	redirects = command->redirects;
	if (get_redir_fds(&input_fd, &output_fd, redirects, exec) == ERROR)
	{
		close_fds(&input_fd, &output_fd, exec->pipes);
		return (ERROR);
	}
	get_pipe_fds(&input_fd, &output_fd, exec);
	if (dup2(input_fd, STDIN_FILENO) == -1)
	{
		close_fds(&input_fd, &output_fd, exec->pipes);
		return (ERROR);
	}
	if (dup2(output_fd, STDOUT_FILENO) == -1)
	{
		close_fds(&input_fd, &output_fd, exec->pipes);
		return (ERROR);
	}
	return (close_fds(&input_fd, &output_fd, exec->pipes));
}
