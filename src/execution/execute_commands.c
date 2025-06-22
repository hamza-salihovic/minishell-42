/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_commands.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 11:33:48 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/21 20:19:02 by vpoka            ###   ########.fr       */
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
		return (b_env(command, *(exec->env_ptr)));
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

static void	execute_external_command(t_command *command, t_executor *exec)
{
	char	*cmd_path;
	int		exit_code;

	cmd_path = NULL;
	exit_code = get_cmd_path(&cmd_path, command->args, *(exec->env_ptr));
	if (exit_code != SUCCESS)
		exit_child(exit_code);
	execve(cmd_path, command->args, *(exec->env_ptr));
	custom_perror("execution", (command->args)[0]);
	exit_child(ERROR_PERMS_DENIED);
}

static void	execute_child_process(t_command *command, t_executor *exec)
{
	set_signals(SIG_DEFAULT);
	if (process_redirects(command, exec) == ERROR)
		exit_child(EXIT_FAILURE);
	if (is_builtin(command->args))
		exit_child(execute_builtin(command->args, exec));
	execute_external_command(command, exec);
}

// docs
pid_t	execute_command(t_command *command, t_executor *exec)
{
	pid_t	pid;

	if (!command || !command->args || !exec->env_ptr)
		return (-1);
	pid = fork();
	if (pid == -1)
		return (custom_perror("execution", "failed to fork process"), -1);
	if (pid == 0)
		execute_child_process(command, exec);
	return (pid);
}
