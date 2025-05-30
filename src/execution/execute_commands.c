/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_commands.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 11:33:48 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/30 23:54:19 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Executes a built-in shell command.
 *
 * Determines which built-in command was specified in the command array and
 * calls the appropriate handler function. Supported built-ins include: cd,
 * echo, env, exit, export, pwd, and unset. The function validates that the
 * environment pointer is valid before executing any built-in command.
 *
 * @param command NULL-terminated array of command arguments where command[0]
 *                is the built-in command name
 * @param exec The executor structure containing command information and
 *             environment variables
 *
 * @return EXIT_SUCCESS if the built-in command executed successfully,
 *         EXIT_FAILURE otherwise
 *
 * @note Checks for NULL environment variable pointer before execution.
 *       Returns EXIT_FAILURE if environment is not available.
 */
int	execute_builtin(char **command, t_executor *exec)
{
	int	builtin_cmd;

	if (!exec->env_ptr || !*(exec->env_ptr))
		return (EXIT_FAILURE);
	builtin_cmd = is_builtin(command);
	if (builtin_cmd == B_CD)
		return (b_cd(command, exec->env_ptr));
	else if (builtin_cmd == B_ECHO)
		return (b_echo(command));
	else if (builtin_cmd == B_ENV)
		return (b_env(*(exec->env_ptr)));
	else if (builtin_cmd == B_EXIT)
		return (b_exit(exec->last_exit, command));
	else if (builtin_cmd == B_EXPORT)
		return (b_export(command, exec->env_ptr));
	else if (builtin_cmd == B_PWD)
		return (b_pwd());
	else if (builtin_cmd == B_UNSET)
		return (b_unset(command, exec->env_ptr));
	return (EXIT_FAILURE);
}

/**
 * @brief Executes a shell command in a child process.
 *
 * Creates a child process using fork() and executes the specified command
 * within it. In the child process, handles redirections, checks for built-in
 * commands, and executes external commands by resolving their paths and
 * using execve(). The parent process returns the child's PID for tracking.
 *
 * @param command Pointer to command structure containing arguments and
 *                redirection information
 * @param exec The executor structure containing command information and
 *             environment variables
 *
 * @return The process ID (pid) of the created child process on success, or
 *         -1 on failure
 *
 * @note If command execution fails in the child process, appropriate error
 *       messages are displayed and the child process exits with an error
 *       code.
 * @warning The child process does not return from this function on success;
 *          it either executes the command via execve() or exits.
 */
pid_t	execute_command(t_command *command, t_executor *exec)
{
	pid_t	pid;
	char	*cmd_path;

	if (!command || !command->args || !exec->env_ptr)
		return (-1);
	pid = fork();
	if (pid == -1)
		return (custom_perror("execution", "failed to fork process", -1));
	if (pid == 0)
	{
		if (process_redirects(command, exec) == ERROR)
			exit_child(EXIT_FAILURE, command, exec);
		if (is_builtin(command->args))
			exit_child(execute_builtin(command->args, exec), command, exec);
		cmd_path = get_cmd_path(command->args, *(exec->env_ptr));
		if (!cmd_path)
			exit_child(EXIT_FAILURE, command, exec);
		execve(cmd_path, command->args, *(exec->env_ptr));
		free(cmd_path);
		custom_perror("execution", (command->args)[0], 0);
		exit_child(EXIT_FAILURE, command, exec);
	}
	return (pid);
}
