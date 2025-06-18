/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 18:50:00 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/13 12:32:46 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

/**
 * @brief Check if an argument is a valid variable identifier.
 *
 * Scans the input string up to the '=' character or the end of the string.
 * It ensures the first character is alphabetic or an underscore, and
 * subsequent characters (before '=') are alphanumeric or underscores.
 * An empty identifier part is also considered invalid.
 *
 * @param arg The string argument to validate (e.g., "VAR=value" or "VAR").
 * @return true if the identifier part of the argument is invalid,
 *             false otherwise.
 */
static bool	is_invalid_identifier(char *arg)
{
	int	arg_pos;

	arg_pos = 0;
	while (arg[arg_pos] && arg[arg_pos] != '=')
	{
		if (arg[arg_pos] != '_' && !ft_isalpha(arg[arg_pos]))
		{
			if (arg_pos == 0 || !ft_isdigit(arg[arg_pos]))
				return (true);
		}
		arg_pos++;
	}
	if (arg_pos == 0)
		return (true);
	return (false);
}

/**
 * @brief Implements the shell builtin export command functionality.
 *
 * This function handles the export builtin command, which is used to
 * set environment variables and display them. When called without
 * arguments, it displays all environment variables in sorted order.
 * When called with arguments, it validates each argument as a valid
 * variable identifier and sets the corresponding environment variable.
 *
 * @param args Array of command arguments where args[0] is "export" and
 *             args[1..n] are variable assignments in the format "VAR=value"
 *             or just "VAR" to declare without assignment.
 * @param env_ptr Double pointer to the environment array. This allows the
 *                function to modify the environment by reallocating the
 *                array if necessary when adding new variables.
 *
 * @return SUCCESS (0) if all operations completed successfully, or ERROR (1)
 *         if any invalid identifiers were encountered. Returns ERROR
 *         immediately on memory allocation failures.
 *
 * @note If no arguments are provided (only "export"), the function displays
 *       all environment variables in sorted order using
 *       print_sorted_env_vars().
 * @note Invalid identifiers generate error messages to stderr but do not
 *       stop processing of remaining arguments.
 * @note The function modifies the environment array pointed to by env_ptr,
 *       potentially reallocating it to accommodate new variables.
 *
 * @see is_invalid_identifier()
 * @see set_env_var()
 * @see print_sorted_env_vars()
 */
int	b_export(char **args, char ***env_ptr)
{
	char	**env;
	int		arg_index;
	int		exit_code;

	if (!args || !*args || !env_ptr || !*env_ptr)
		return (ERROR);
	env = *env_ptr;
	arg_index = 1;
	if (!args[arg_index])
		return (print_sorted_env_vars((const char **)env));
	exit_code = SUCCESS;
	while (args[arg_index])
	{
		if (is_invalid_identifier(args[arg_index]))
		{
			ft_putstr_fd("minishell: export: '", STDERR_FILENO);
			ft_putstr_fd(args[arg_index], STDERR_FILENO);
			ft_putstr_fd("': invalid input\n", STDERR_FILENO);
			exit_code = ERROR;
		}
		else if (set_env_var(args[arg_index], env_ptr))
			return (ERROR);
		arg_index++;
	}
	return (exit_code);
}

// comp:
// make -C libft/
// cc src/built-ins/*.c src/built-ins/*/*.c libft/libft.a -o minishell -g
/*
fct:
int	main(int i, char **c, char **e)
{
	char	**ec;

	ec = deep_copy_string_array((const char **)e);
	builtin_export(c, &ec);
	free_pointer_array((void **)ec);
	return (0);
}
*/
