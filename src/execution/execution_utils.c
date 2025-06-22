/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 12:10:39 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/21 18:17:02 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Identifies if a command is one of the shell's builtin commands.
 *
 * Compares the first argument of the command array with a predefined list
 * of builtin commands: cd, echo, env, exit, export, pwd, and unset. Uses
 * string comparison to match the command name exactly, including the null
 * terminator to prevent partial matches.
 *
 * @param command Array of command strings where command[0] is the command
 *                name to check
 *
 * @return Integer from 1-7 if command is a builtin (corresponding to the
 *         position in the cmd_names array), 0 if not a builtin
 *
 * @note Returns 0 if command parameter is NULL or empty. The return value
 *       can be used with the builtin enumeration constants for dispatch.
 */
int	is_builtin(char **command)
{
	const char	*cmd_names[] = {"cd", "echo", "env", "exit", "export", "pwd",
		"unset", NULL};
	int			index;
	int			cmd_name_len;

	if (!command || !command[0])
		return (0);
	index = 0;
	while (cmd_names[index])
	{
		cmd_name_len = ft_strlen(cmd_names[index]);
		if (ft_strncmp(command[0], cmd_names[index], (cmd_name_len + 1)) == 0)
			return (index + 1);
		index++;
	}
	return (0);
}

/**
 * @brief Determines if the command list contains a single exit command.
 *
 * This function checks if the command list consists of exactly one command
 * and if that command is the built-in 'exit' command. This is used to
 * handle special termination logic for the shell, allowing immediate exit
 * without waiting for other processes.
 *
 * @param commands Pointer to the first command in a linked list of commands
 *
 * @return true if the command list contains only an exit command, false
 *         otherwise
 *
 * @note Returns false if commands is NULL or if there's more than one
 *       command in the list.
 */
bool	single_exit_command(t_command *commands)
{
	if (!commands || (commands && commands->next))
		return (false);
	if (is_builtin(commands->args) == B_EXIT)
		return (true);
	return (false);
}

/**
 * @brief Closes a file descriptor if it is valid and greater than 2.
 *
 * This function attempts to close the file descriptor pointed to by fd.
 * If the file descriptor is invalid (-1) or less than or equal to 2
 * (standard streams), it does nothing. If the close operation fails, it
 * prints a detailed error message to STDERR and returns ERROR.
 *
 * @param fd Pointer to the file descriptor to be closed. The value is set
 *           to -1 after successful closing.
 *
 * @return SUCCESS if the file descriptor was successfully closed or was
 *         invalid, ERROR if the close operation failed
 *
 * @note Standard file descriptors (0, 1, 2) are never closed by this
 *       function to preserve shell functionality.
 */
int	better_close(int *fd)
{
	if (!fd || *fd == -1)
		return (SUCCESS);
	if (*fd > 2 && close(*fd) == -1)
	{
		ft_putstr_fd("minishell: close failed for: ", STDERR_FILENO);
		ft_putnbr_fd(*fd, STDERR_FILENO);
		ft_putstr_fd(": ", STDERR_FILENO);
		ft_putendl_fd(strerror(errno), STDERR_FILENO);
		return (ERROR);
	}
	*fd = -1;
	return (SUCCESS);
}

/**
 * @brief Counts the total number of commands in a command linked list.
 *
 * This function traverses a linked list of t_command structures and counts
 * the total number of commands present. It starts with a count of 1 for
 * the first command and increments for each additional command found by
 * following the next pointers.
 *
 * @param commands Pointer to the first command in the linked list
 *
 * @return The total number of commands in the list, or 0 if the list is
 *         NULL
 *
 * @note Assumes a properly formed linked list where the last command has
 *       a NULL next pointer.
 */
int	count_commands(t_command *commands)
{
	t_command	*current_command;
	int			command_counter;

	if (!commands)
		return (0);
	current_command = commands;
	command_counter = 1;
	while (current_command->next)
	{
		command_counter++;
		current_command = current_command->next;
	}
	return (command_counter);
}
