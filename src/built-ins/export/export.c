/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 18:50:00 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/04 16:19:03 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/builtins.h"

/**
 * @brief Check if an argument is a valid variable identifier.
 *
 * Scans the input string up to the '=' character or the end of the string.
 * It ensures the first character is alphabetic or an underscore, and
 * subsequent characters (before '=') are alphanumeric or underscores.
 * An empty identifier part is also considered invalid.
 *
 * @param arg The string argument to validate (e.g., "VAR=value" or "VAR").
 * @return int Returns 1 if the identifier part of the argument is invalid,
 *             0 otherwise.
 */
static int	invalid_input(char *arg)
{
	int	char_index;

	char_index = 0;
	while (arg[char_index] && arg[char_index] != '=')
	{
		if (arg[char_index] != '_' && !ft_isalpha(arg[char_index]))
		{
			if (char_index == 0 || !ft_isdigit(arg[char_index]))
				return (1);
		}
		char_index++;
	}
	if (char_index == 0)
		return (1);
	return (0);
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
 * @return int Returns 0 on success. Returns 1 if memory allocation fails
 *             during environment modification or if essential pointers are NULL.
 *             Prints error messages to STDERR for invalid identifiers but
 *             continues processing other arguments.
 * @note Modifies the environment pointed to by env_ptr.
 */
int	b_export(char **args, char ***env_ptr)
{
	char	**env;
	int		arg;

	if (!args || !*args || !env_ptr || !*env_ptr)
		return (1);
	env = *env_ptr;
	arg = 1;
	if (!args[arg])
		return (print_all((const char **)env));
	while (args[arg])
	{
		if (invalid_input(args[arg]))
		{
			ft_putstr_fd("minishell: export: '", STDERR_FILENO);
			ft_putstr_fd(args[arg], STDERR_FILENO);
			ft_putstr_fd("': invalid input\n", STDERR_FILENO);
		}
		else if (set_env_var(args[arg], env_ptr))
			return (1);
		arg++;
	}
	return (0);
}

// comp:
// make -C libft/
//cc src/built-ins/*.c src/built-ins/*/*.c libft/libft.a -o minishell -g
/*
fct:
int main(int i, char **c, char **e)
{
	char **ec = duplicate_str_array((const char **)e);
	b_export(c, &ec);
	free_ptr_array((void **)ec);
	return (0);
}
*/