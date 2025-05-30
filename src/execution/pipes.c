/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 18:40:42 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/28 13:02:53 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/execution.h"

/**
 * @brief Closes all file descriptors in a pipe array.
 *
 * This function iterates through a NULL-terminated array of pipe file
 * descriptor pairs and closes each pair of file descriptors. It uses
 * better_close() to safely close each file descriptor, handling error
 * conditions appropriately.
 *
 * @param pipes Double pointer to an array of pipe file descriptor pairs.
 *              Each element points to an array of two integers representing
 *              read and write ends of a pipe.
 *
 * @return SUCCESS if all file descriptors were closed successfully or the
 *         array was empty, ERROR if any close operation failed
 *
 * @note Handles NULL or empty pipe arrays gracefully by returning SUCCESS.
 */
int	close_pipes(int **pipes)
{
	int	index;
	int	close_status;

	if (!pipes || !*pipes)
		return (SUCCESS);
	index = 0;
	while (pipes[index])
	{
		close_status = better_close(pipes[index]);
		if (close_status == ERROR)
			return (ERROR);
		close_status = better_close(pipes[index] + 1);
		if (close_status == ERROR)
			return (ERROR);
		index++;
	}
	return (SUCCESS);
}

/**
 * @brief Creates a single pipe with two file descriptors.
 *
 * This static helper function allocates memory for a pair of file
 * descriptors and creates a pipe using the pipe() system call. If memory
 * allocation or pipe creation fails, it performs cleanup and returns NULL.
 * The file descriptors are initialized to -1 before pipe creation.
 *
 * @return Pointer to an array of two integers representing read and write
 *         ends of pipe, or NULL if allocation or pipe creation fails
 *
 * @note The returned array must be freed by the caller after use.
 * @warning Prints error message to stderr if pipe creation fails.
 */
static int	*create_pipe(void)
{
	int	*pipe_fds;

	pipe_fds = ft_calloc(2, sizeof(int));
	if (!pipe_fds)
		return (NULL);
	pipe_fds[0] = -1;
	pipe_fds[1] = -1;
	if (pipe(pipe_fds) == -1)
	{
		free(pipe_fds);
		custom_perror("execution", "pipe creation failed", 1);
		return (NULL);
	}
	return (pipe_fds);
}

/**
 * @brief Creates an array of pipe file descriptors for command execution.
 *
 * This function calculates how many pipes are needed based on the command
 * list (number of commands minus one), allocates memory for an array of
 * pipe file descriptor pairs, and initializes each pipe using create_pipe().
 * The resulting array is NULL-terminated for easy iteration.
 *
 * @param pipes_ptr Triple pointer where the resulting pipe array will be
 *                  stored
 * @param commands Pointer to the first command in a linked list of commands
 *
 * @return SUCCESS on successful creation of all pipes, ERROR on
 *         failure (memory allocation or pipe creation)
 *
 * @note Performs cleanup on error, freeing all allocated resources
 *       including successfully created pipes.
 */
int	create_pipes(int ***pipes_ptr, t_command *commands)
{
	int	**pipe_fds;
	int	pipe_index;
	int	pipes;

	if (!pipes_ptr)
		return (std_error("execution: create_pipes", FEW_ARGS));
	pipes = count_commands(commands) - 1;
	pipe_fds = ft_calloc(pipes + 1, sizeof(int *));
	if (!pipe_fds)
		return (std_error("execution: pipes.c/114", MEM_FAIL));
	pipe_index = 0;
	while (pipe_index < pipes)
	{
		pipe_fds[pipe_index] = create_pipe();
		if (!pipe_fds[pipe_index])
		{
			close_pipes(pipe_fds);
			free_pointer_array((void **)pipe_fds);
			return (ERROR);
		}
		pipe_index++;
	}
	pipe_fds[pipe_index] = NULL;
	*pipes_ptr = pipe_fds;
	return (SUCCESS);
}
