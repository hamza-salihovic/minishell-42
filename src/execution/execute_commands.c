/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_commands.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 11:33:48 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/23 17:01:18 by vpoka            ###   ########.fr       */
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
		return (b_exit(command));
	else if (builtin_cmd == B_EXPORT)
		return (b_export(command, exec->env_ptr));
	else if (builtin_cmd == B_PWD)
		return (b_pwd((const char **)*(exec->env_ptr)));
	else if (builtin_cmd == B_UNSET)
		return (b_unset(command, exec->env_ptr));
	return (EXIT_FAILURE);
}

/**
 * @brief Executes an external command by resolving its path and calling execve.
 *
 * This function resolves the full path of an external command using the PATH
 * environment variable, then replaces the current process image with the
 * external command using execve. If the command path cannot be resolved or
 * execve fails, the child process exits with an appropriate error code.
 *
 * @param command Pointer to the command structure containing the command
 *                arguments and other execution context
 * @param exec Pointer to the executor structure containing environment
 *             variables and execution state information
 *
 * @note This function is designed to be called within a child process and
 *       will not return on successful execution. It calls exit_child() on
 *       both success and failure scenarios.
 * @note The function assumes command->args[0] contains the command name.
 *
 * @see get_cmd_path()
 * @see exit_child()
 */
static void	execute_external_command(t_command *command, t_executor *exec)
{
	char	*cmd_path;
	int		exit_code;

	cmd_path = NULL;
	exit_code = get_cmd_path(&cmd_path, command->args, *(exec->env_ptr));
	if (exit_code != SUCCESS)
		exit_child(exit_code);
	execve(cmd_path, command->args, *(exec->env_ptr));
	exit_child(get_error_code((command->args)[0]));
}

/**
 * @brief Executes a command within a child process context.
 *
 * This function handles the complete execution flow for a command within a
 * child process. It first sets up default signal handling, processes any
 * input/output redirections, then determines whether to execute a built-in
 * command or an external command. The function does not return on successful
 * execution as it calls exit_child() or exec functions.
 *
 * @param command Pointer to the command structure containing the command
 *                arguments, redirections, and other execution context
 * @param exec Pointer to the executor structure containing environment
 *             variables and execution state information
 *
 * @note This function is designed to be called only within a child process.
 *       It will terminate the child process via exit_child() or exec calls.
 * @note Signal handling is reset to default behavior before execution.
 * @note If redirection processing fails, the child exits with EXIT_FAILURE.
 *
 * @see set_signals()
 * @see process_redirects()
 * @see execute_builtin()
 * @see execute_external_command()
 */
static void	execute_child_process(t_command *command, t_executor *exec)
{
	set_signals(SIG_DEFAULT);
	if (process_redirects(command, exec) == ERROR)
		exit_child(EXIT_FAILURE);
	if (is_builtin(command->args))
		exit_child(execute_builtin(command->args, exec));
	execute_external_command(command, exec);
}

/**
 * @brief Executes a command by forking a new process.
 *
 * This function creates a new child process using fork() and executes the
 * specified command within that child process. The parent process returns
 * the process ID of the child, while the child process executes the command
 * and does not return. Input validation ensures all required parameters are
 * present before attempting to fork.
 *
 * @param command Pointer to the command structure containing the command
 *                arguments, redirections, and execution context. Must not
 *                be NULL and must contain valid args array.
 * @param exec Pointer to the executor structure containing environment
 *             variables and execution state. The env_ptr field must be valid.
 *
 * @return Process ID of the child process on success in the parent process,
 *         -1 on failure (invalid parameters or fork failure). The child
 *         process does not return from this function.
 *
 * @note The child process calls execute_child_process() and does not return.
 * @note Fork failure results in a custom error message being printed.
 * @note Function performs input validation on all critical parameters.
 *
 * @see fork()
 * @see execute_child_process()
 * @see custom_perror()
 */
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
