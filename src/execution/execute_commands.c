/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_commands.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 11:33:48 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/15 19:47:24 by vpoka            ###   ########.fr       */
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

/**
 * @brief Executes a command in a forked child process.
 *
 * Creates a new child process using fork() and executes the specified
 * command within it. The function handles both built-in commands and
 * external executables by first processing any redirections, then
 * determining if the command is a built-in or external program.
 * For external programs, it resolves the command path and uses execve()
 * to replace the child process image.
 *
 * @param command Pointer to a t_command structure containing the command
 *                arguments and redirection information. Must not be NULL
 *                and must have a valid args array.
 * @param exec Pointer to the executor structure containing environment
 *             variables and execution context. Must not be NULL and
 *             must have a valid env_ptr.
 *
 * @return The process ID (PID) of the created child process on success,
 *         or -1 on failure (invalid parameters or fork failure).
 *
 * @note The child process handles its own cleanup and exit using
 *       exit_child() function. The parent process receives the PID
 *       for process management.
 * @warning If fork() fails, an error message is output to stderr.
 *          The child process will exit with appropriate error codes
 *          if command execution fails.
 */
pid_t	execute_command(t_command *command, t_executor *exec)
{
	pid_t	pid;
	char	*cmd_path;
	int		exit_code;

	if (!command || !command->args || !exec->env_ptr)
		return (-1);
	pid = fork();
	if (pid == -1)
		return (custom_perror("execution", "failed to fork process", -1));
	if (pid == 0)
	{
		if (process_redirects(command, exec) == ERROR)
			exit_child(EXIT_FAILURE, exec);
		if (is_builtin(command->args))
			exit_child(execute_builtin(command->args, exec), exec);
		cmd_path = NULL;
		exit_code = get_cmd_path(&cmd_path, command->args, *(exec->env_ptr));
		if (exit_code != SUCCESS)
			exit_child(exit_code, exec);
		execve(cmd_path, command->args, *(exec->env_ptr));
		free(cmd_path);
		custom_perror("execution", (command->args)[0], 0);
		exit_child(ERROR_PERMS_DENIED, exec);
	}
	return (pid);
}
