/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 11:36:48 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/29 16:29:21 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/execution.h"

/**
 * @brief Cleans up resources and exits child process with specified code.
 *
 * This function performs proper cleanup of resources held by the executor
 * structure before exiting a child process with the specified exit code.
 * It systematically frees command structures, pipes, process ID array, and
 * environment variables if they exist. The function ensures no memory leaks
 * occur before process termination.
 *
 * @param exit_code Integer exit status to be returned by the process.
 *                  Should be EXIT_SUCCESS (0) for successful execution or
 *                  EXIT_FAILURE (1) for errors.
 * @param command   Pointer to the command structure to be freed. Can be NULL,
 *                  in which case command cleanup is skipped.
 * @param exec      Pointer to executor structure containing resources to
 *                  clean up. Can be NULL, in which case executor cleanup
 *                  is skipped.
 *
 * @note This function should only be called from a child process as it
 *       calls exit() and does not return.
 * @warning This function terminates the calling process. Do not call from
 *          the main shell process unless intentional termination is desired.
 */
void	exit_child(int exit_code, t_command *command, t_executor *exec)
{
	if (command)
	{
		free_commands(command);
		command = NULL;
	}
	if (exec)
	{
		if (exec->commands)
		{
			free_commands(exec->commands);
			exec->commands = NULL;
		}
		if (exec->pipes)
		{
			free_pointer_array((void **)exec->pipes);
			exec->pipes = NULL;
		}
		if (exec->pids)
		{
			free(exec->pids);
			exec->pids = NULL;
		}
		free_pointer_array((void **)*(exec->env_ptr));
	}
	exit(exit_code);
}

/**
 * @brief Waits for completion of child processes and collects exit statuses.
 *
 * This function waits for each child process in the array to complete and
 * retrieves its exit status. It handles both normal process termination and
 * signal termination, returning an appropriate exit code based on the
 * termination method. The function processes all PIDs sequentially and
 * returns the exit status of the last successfully waited process.
 *
 * @param pids Array of process IDs to wait for. Each element should contain
 *             a valid PID > 0, or be ignored if <= 0.
 * @param pid_count Number of processes in the pids array
 *
 * @return Exit code of the last process, or 1 if waitpid fails, or signal
 *         code + 128 if process was terminated by a signal
 *
 * @note Only processes with PIDs > 0 are waited for. Invalid PIDs are
 *       silently skipped.
 */
int	wait_for_child_processes(int *pids, int pid_count)
{
	int	pid_index;
	int	status;
	int	exit_code;

	if (!pids || !*pids)
		return (EXIT_FAILURE);
	exit_code = EXIT_SUCCESS;
	pid_index = 0;
	while (pid_index < pid_count)
	{
		if (pids[pid_index] > 0)
		{
			if (waitpid(pids[pid_index], &status, 0) == -1)
			{
				custom_perror("execution", NULL, 0);
				exit_code = 1;
			}
			else if (WIFEXITED(status))
				exit_code = WEXITSTATUS(status);
			else if (WIFSIGNALED(status))
				exit_code = 128 + WTERMSIG(status);
		}
		pid_index++;
	}
	return (exit_code);
}

/**
 * @brief Performs final cleanup after command execution.
 *
 * This function closes all pipes, waits for all child processes to complete,
 * frees allocated memory for pipes and process IDs, and cleans up temporary
 * files. It serves as the main cleanup routine after command execution,
 * ensuring proper resource deallocation and process synchronization.
 *
 * @param error Initial error status. If non-zero, this error code will be
 *              returned instead of the child process exit code.
 * @param exec Pointer to the executor structure containing execution
 *             resources including pipes, PIDs, and heredoc filename.
 *
 * @return Exit code of the last command as returned by
 *         wait_for_child_processes, or the error parameter if non-zero
 *
 * @note Removes temporary heredoc file if it exists. All allocated memory
 *       is freed regardless of error status.
 */
int	cleanup_execution(int error, t_executor *exec)
{
	int	exit_code;

	if (!exec)
		return (std_error("execution cleanup", FEW_ARGS));
	if (close_pipes(exec->pipes) == ERROR)
		error = 1;
	exit_code = wait_for_child_processes(exec->pids, exec->cmd_count);
	if (exec->pids)
		free(exec->pids);
	if (exec->pids)
		free_pointer_array((void **)exec->pipes);
	if (exec->heredoc_filename
		&& heredoc_cleanup(&(exec->heredoc_filename)) == ERROR)
		error = 1;
	if (error != 0)
		exit_code = error;
	return (exit_code);
}
