/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 14:10:46 by vpoka             #+#    #+#             */
/*   Updated: 2025/04/18 15:36:00 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"


/**
 * @brief Handles shell exit command with optional status code
 * 
 * Processes the exit command arguments and returns appropriate exit code.
 * In interactive mode, prints "exit" to stderr. Validates numeric arguments.
 * 
 * @param interactive Whether shell is in interactive mode (prints "exit")
 * @param args Command arguments array (args[1] is exit status if provided)
 * @return int Exit status code:
 *             - Last exit code if no arguments (not implemented yet)
 *             - 1 if too many arguments
 *             - 2 if non-numeric argument
 *             - Converted numeric value of first argument otherwise
 * @note In interactive mode, prints "exit" to STDERR_FILENO
 * @note Returns without exiting if multiple arguments provided
 * @note Returns 2 if argument contains non-digit characters
 */
int	b_exit(int interactive, char **args)
{
	char	exit_code;
	int		char_pos;

	if (!args)
		return (1);
	exit_code = 0;
	if (interactive)
		ft_putstr_fd("exit\n", STDERR_FILENO);
	if (*args && args[1])
	{
		char_pos = 0;
		if (args[1][char_pos] == '+' || args[1][char_pos] == '-')
			char_pos++;
		while (ft_isdigit((int)args[1][char_pos]))
			char_pos++;
		if ((char)args[1][char_pos] != '\0')
			return (2);
		else if (args[2])
			return (1);
		else
			exit_code = ft_atoi((const char *)args[1]);
	}
	return ((int)exit_code);
}
