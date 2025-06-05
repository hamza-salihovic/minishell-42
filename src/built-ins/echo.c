/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 16:20:52 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/04 14:51:22 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Validates whether a string represents a valid -n flag for echo.
 *
 * This function checks if the provided string is a valid -n flag that
 * suppresses the trailing newline in echo output. A valid -n flag must
 * start with a hyphen followed by one or more 'n' characters and nothing
 * else (e.g., "-n", "-nn", "-nnn").
 *
 * @param str The string to validate as a potential -n flag. Can be NULL.
 * @return True if the string is a valid -n flag, false otherwise.
 * @note Returns false for NULL input or any string that doesn't match
 *       the exact pattern of '-' followed by one or more 'n' characters.
 */
static bool	is_valid_n_flag(char *str)
{
	int	char_index;

	char_index = 0;
	if (!str || str[char_index] != '-')
		return (false);
	char_index++;
	if (str[char_index] != 'n')
		return (false);
	while (str[char_index] == 'n')
		char_index++;
	return (str[char_index] == '\0');
}

/**
 * @brief Prints command-line arguments separated by single spaces.
 *
 * This function outputs all provided arguments to standard output,
 * separating each argument with a single space character. The first
 * argument is printed without a leading space, and subsequent arguments
 * are preceded by a space.
 *
 * @param args Array of string arguments to print. Can be NULL or empty.
 * @note If args is NULL or args[0] is NULL, the function returns early
 *       without printing anything.
 * @note Output is written directly to STDOUT_FILENO without buffering.
 */
static void	print_args(char **args)
{
	int	arg_index;

	if (!args || !args[0])
		return ;
	ft_putstr_fd(args[0], STDOUT_FILENO);
	arg_index = 1;
	while (args[arg_index])
	{
		ft_putchar_fd(' ', STDOUT_FILENO);
		ft_putstr_fd(args[arg_index], STDOUT_FILENO);
		arg_index++;
	}
}

/**
 * @brief Implements the echo builtin command for the minishell.
 *
 * This function replicates the behavior of the standard echo command,
 * including support for the -n flag which suppresses the trailing
 * newline. It processes multiple consecutive -n flags and prints all
 * remaining arguments separated by spaces. The function follows POSIX
 * echo behavior where multiple -n flags are treated as a single flag.
 *
 * @param args Array of command arguments where args[0] is the command
 *             name ("echo") and subsequent elements are the arguments
 *             to echo. Must not be NULL.
 * @return SUCCESS (0) on successful execution, or an error code from
 *         std_error() if insufficient arguments are provided.
 * @note The -n flag can appear multiple times consecutively (e.g.,
 *       "-n", "-nn", "-nnn") and all will be consumed to suppress
 *       the newline.
 * @see print_args() for argument output implementation
 * @see is_valid_n_flag() for -n flag validation logic
 */
int	b_echo(char **args)
{
	bool	suppress_newline;
	int		arg_index;

	if (!args || !args[0])
		return (std_error("echo", FEW_ARGS));
	suppress_newline = false;
	arg_index = 1;
	while (args[arg_index] && is_valid_n_flag(args[arg_index]))
		arg_index++;
	if (arg_index > 1)
		suppress_newline = true;
	print_args(args + arg_index);
	if (!suppress_newline)
		ft_putchar_fd('\n', STDOUT_FILENO);
	return (SUCCESS);
}

// cmp:
// make -C libft/
// cc src/built-ins/*.c src/built-ins/*/*.c libft/libft.a -o minishell -g
/*
fct:
int	main(int i, char **c)
{
	int	res;

	(void)i;
	res = b_echo(c);
	return (res);
}
*/
