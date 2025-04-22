/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 14:10:46 by vpoka             #+#    #+#             */
/*   Updated: 2025/04/22 18:33:25 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Converts string to long with error checking
 * 
 * Parses numeric string to long while checking for overflow.
 * Handles optional leading +/- sign. Sets error flag if
 * value exceeds LONG_MAX range.
 * 
 * @param error Pointer to bool flag for overflow errors
 * @param str String to convert to long
 * @return Converted long value (0 on error)
 * @note On overflow, prints error message to STDERR
 */
static long	ft_atol(bool *error, const char *str)
{
	bool		is_minus;
	long long	result;

	result = 0;
	is_minus = false;
	*error = false;
	if (*str == '-')
		is_minus = true;
	if (*str == '-' || *str == '+')
		str++;
	while (ft_isdigit(*str))
	{
		result = result * 10 + (*str++ - '0');
		if ((is_minus && result >= LONG_MAX) || result > LONG_MAX)
		{
			*error = true;
			ft_putstr_fd("minishell: exit: not in range of Long\n",
				STDERR_FILENO);
			return (0);
		}
	}
	if (is_minus)
		result = -result;
	return ((long)result);
}

/**
 * @brief Validates and calculates exit code from args
 * 
 * Processes exit command arguments, validating numeric
 * input and checking for too many arguments. Uses ft_atol
 * for conversion with bounds checking.
 * 
 * @param char_pos Starting position in string to validate
 * @param args Command arguments array
 * @return Exit status code (1 for too many args, 2 for invalid number)
 * @note Prints appropriate error messages to STDERR 
 */
static int	get_exit_code(int char_pos, char **args)
{
	long	exit_code;
	bool	error;

	if ((char)args[1][char_pos] != '\0')
	{
		ft_putstr_fd("minishell: exit: numeric argument required\n",
			STDERR_FILENO);
		return (2);
	}
	if (args[2])
	{
		ft_putstr_fd("minishell: exit: too many arguments\n",
			STDERR_FILENO);
		return (1);
	}
	else
	{
		exit_code = ft_atol(&error, (const char *)args[1]);
		if (error)
			return (2);
		exit_code = exit_code & 255;
	}
	return ((int)exit_code);
}

/**
 * @brief Implements shell exit builtin command
 * 
 * Handles shell exit command with optional status code.
 * Validates arguments and returns appropriate exit code.
 * Prints "exit" message in interactive mode.
 * 
 * @param interactive Whether shell is in interactive mode
 * @param last_exit Previous exit status to use if no args
 * @param args Command arguments array
 * @return Calculated exit status code
 * @note Exit code is masked to 8 bits (0-255 range) 
 */
int	b_exit(bool interactive, int last_exit, char **args)
{
	int	exit_code;
	int	char_pos;

	if (interactive)
		ft_putstr_fd("exit\n", STDERR_FILENO);
	exit_code = last_exit;
	if (*args && args[1])
	{
		char_pos = 0;
		if (args[1][char_pos] == '+' || args[1][char_pos] == '-')
			char_pos++;
		while (ft_isdigit((int)args[1][char_pos]))
			char_pos++;
		exit_code = get_exit_code(char_pos, args);
	}
	return (exit_code);
}
