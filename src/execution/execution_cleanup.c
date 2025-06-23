/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_cleanup.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 11:36:48 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/23 18:06:02 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Terminates child process with cleanup and specified exit code.
 *
 * This function performs essential cleanup operations before terminating
 * a child process. It clears the global linked list to free allocated
 * memory and then exits the process with the provided exit code. This
 * function is typically called in child processes when they need to
 * terminate cleanly after encountering an error or completing execution.
 *
 * @param exit_code The exit status code to return to the parent process.
 *                  Standard values include 0 for success, non-zero for
 *                  various error conditions.
 *
 * @note This function does not return as it calls exit(). All allocated
 *       memory in the global list is freed before termination.
 * @warning This function should only be called in child processes, not
 *          in the main shell process, as it will terminate the entire
 *          process.
 */
void	exit_child(int exit_code)
{
	ft_lstclear(get_list_head(), &free);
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
				custom_perror("waitpid", NULL);
			if (WIFSIGNALED(status))
			{
				ft_putstr_fd("\n", STDERR_FILENO);
				exit_code = FATAL_ERROR + WTERMSIG(status);
			}
			else if (WIFEXITED(status))
				exit_code = WEXITSTATUS(status);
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
		return (std_error("execution cleanup", FEW_ARGS), ERROR);
	if (close_pipes(exec->pipes) == ERROR)
		error = 1;
	exit_code = wait_for_child_processes(exec->pids, exec->cmd_count);
	if (exec->pids)
		w_free(exec->pids);
	if (exec->pids)
		free_pointer_array((void **)exec->pipes);
	if (exec->heredoc_filename
		&& heredoc_cleanup(&(exec->heredoc_filename)) == ERROR)
		error = 1;
	if (error != 0)
		exit_code = error;
	set_signals(SIG_MAIN);
	return (exit_code);
}
