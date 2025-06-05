/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 14:05:33 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/04 15:29:46 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Sets up the execution environment for commands.
 *
 * This function prepares the execution environment by counting commands,
 * setting up heredocs, allocating memory for process IDs, and creating
 * pipes for inter-process communication if multiple commands need to be
 * executed. It initializes the executor structure with all necessary
 * resources for command execution.
 *
 * @param commands Pointer to the first command in a linked list of commands
 *                 to be executed
 * @param exec Pointer to the executor structure to be initialized with
 *             execution resources
 *
 * @return SUCCESS if setup was successful, ERROR if memory allocation failed
 *         or pipe creation failed
 *
 * @note Frees allocated memory for PIDs if pipe creation fails. For single
 *       builtin commands, PID array is not allocated.
 */
static int	setup_execution(t_command *commands, t_executor *exec)
{
	exec->cmd_count = count_commands(commands);
	exec->heredoc_filename = setup_heredocs(commands);
	if (!exec->heredoc_filename && count_heredocs(commands) > 0)
		return (ERROR);
	if (exec->cmd_count > 1 || !is_builtin(commands->args))
	{
		exec->pids = ft_calloc(exec->cmd_count + 1, sizeof(pid_t));
		if (!exec->pids)
			return (std_error("execution.c/45", MEM_FAIL));
	}
	if (exec->cmd_count > 1 && create_pipes(&(exec->pipes), commands) == ERROR)
	{
		if (exec->pids)
		{
			free(exec->pids);
			exec->pids = NULL;
		}
		return (ERROR);
	}
	return (SUCCESS);
}

/**
 * @brief Updates the heredoc index for the current command.
 *
 * This function traverses the redirections of the current command and
 * increments the heredoc index for each heredoc redirection found. It
 * ensures that the heredoc filename array index stays synchronized with
 * the heredoc redirections being processed.
 *
 * @param current_command Pointer to the command whose heredoc redirections
 *                        are being processed
 * @param exec Pointer to the executor structure containing the heredoc index
 *             and filename array
 *
 * @note Stops incrementing if there are no more heredoc filenames available
 *       or if the command changes during traversal.
 */
static void	update_heredoc_index(t_command *current_command, t_executor *exec)
{
	t_command	*command;
	t_redir		*redirect;

	command = current_command;
	redirect = command->redirects;
	while (next_heredoc_redirect(command, redirect) == SUCCESS)
	{
		if (!exec->heredoc_filename[exec->heredoc_index])
			break ;
		if (command != current_command)
			break ;
		exec->heredoc_index++;
		redirect = redirect->next;
	}
}

/**
 * @brief Executes a sequence of shell commands.
 *
 * This function is the main entry point for command execution. It
 * initializes the execution environment, launches each command in the
 * sequence using execute_command(), and handles process monitoring and
 * cleanup. It creates child processes for each command with appropriate
 * pipe connections between them. For single builtin commands, it uses a
 * specialized execution path.
 *
 * @param last_exit exit code of last command
 * @param commands Pointer to a linked list of commands to execute
 * @param env_ptr Pointer to the environment variables array
 *
 * @return Exit status of the last command, or EXIT_FAILURE if setup fails
 *
 * @note All resources allocated during execution are properly cleaned up
 *       through cleanup_execution().
 */
int	execute(int last_exit, t_command *commands, char ***env_ptr)
{
	t_executor	exec;

	if (!commands)
		return (0);
	ft_memset(&exec, 0, sizeof(t_executor));
	exec.env_ptr = env_ptr;
	exec.commands = commands;
	exec.last_exit = last_exit;
	if (setup_execution(commands, &exec) == EXIT_FAILURE)
		return (EXIT_FAILURE);
	if (exec.cmd_count == 1 && is_builtin(commands->args))
		return (execute_single_builtin(commands, &exec));
	while (exec.cmd_index < exec.cmd_count && commands)
	{
		exec.pids[exec.cmd_index] = execute_command(commands, &exec);
		if (exec.pids[exec.cmd_index] == -1)
			return (cleanup_execution(EXIT_FAILURE, &exec));
		update_heredoc_index(commands, &exec);
		exec.cmd_index++;
		commands = commands->next;
	}
	return (cleanup_execution(EXIT_SUCCESS, &exec));
}
