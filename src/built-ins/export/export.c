/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 18:50:00 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/31 00:12:50 by vpoka            ###   ########.fr       */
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
 * @brief Execute the export built-in command.
 *
 * If called without arguments, it prints the current environment variables,
 * sorted alphabetically, with "declare -x " prefix.
 * If called with arguments, it attempts to add or modify variables in the
 * environment. It validates each argument's format before setting it.
 *
 * @param args Null-terminated array of strings containing the command and its
 *             arguments. args[0] is "export".
 * @param env_ptr Pointer to the environment variables array (char **). This
 *                allows the function to modify the environment.
 * @return int SUCCESS, or ERROR if memory allocation fails
 *             during environment modification or if essential pointers are NULL.
 *             Prints error messages to STDERR for invalid identifiers but
 *             continues processing other arguments.
 * @note Modifies the environment pointed to by env_ptr.
 */
int	b_export(char **args, char ***env_ptr)
{
	char	**env;
	int		arg_index;

	if (!args || !*args || !env_ptr || !*env_ptr)
		return (ERROR);
	env = *env_ptr;
	arg_index = 1;
	if (!args[arg_index])
		return (print_sorted_env_vars((const char **)env));
	while (args[arg_index])
	{
		if (is_invalid_identifier(args[arg_index]))
		{
			ft_putstr_fd("minishell: export: '", STDERR_FILENO);
			ft_putstr_fd(args[arg_index], STDERR_FILENO);
			ft_putstr_fd("': invalid input\n", STDERR_FILENO);
		}
		else if (set_env_var(args[arg_index], env_ptr))
			return (ERROR);
		arg_index++;
	}
	return (SUCCESS);
}

// comp:
// make -C libft/
//cc src/built-ins/*.c src/built-ins/*/*.c libft/libft.a -o minishell -g
/*
fct:
int main(int i, char **c, char **e)
{
	char **ec = deep_copy_string_array((const char **)e);
	builtin_export(c, &ec);
	free_pointer_array((void **)ec);
	return (0);
}
*/
