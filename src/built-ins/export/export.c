/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 18:50:00 by vpoka             #+#    #+#             */
/*   Updated: 2025/04/29 19:29:34 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/builtins.h"

static int	invalid_input(char *arg)
{
	int	char_index;

	char_index = 0;
	while (arg[char_index] && arg[char_index] != '=')
	{
		if (arg[char_index] != '_' && !ft_isalpha(arg[char_index]))
		{
			if (char_index == 0 || !ft_isdigit(arg[char_index]))
				return (true);
		}
		char_index++;
	}
	if (char_index == 0)
		return (true);
	return (false);
}

int	b_export(char **args, char ***env_ptr)
{
	char	**env;
	int		arg;

	if (!args || !*args || !env_ptr || !*env_ptr)
		return (1);
	env = *env_ptr;
	arg = 1;
	if (!args[arg])
		print_all((const char **)env);
	while (args[arg])
	{
		if (invalid_input(args[arg]))
		{
			ft_putstr_fd("minishell: export: '", STDERR_FILENO);
			ft_putstr_fd(args[arg], STDERR_FILENO);
			ft_putstr_fd("': invalid input\n", STDERR_FILENO);
			//move the msg to the function
		}
		else
		{
			if (set_env_var(args[arg], env_ptr))
				return (1);
		}
		arg++;
	}
	return (0);
}

// comp:
// make -C libft/
// cc src/built-ins/export/*.c src/built-ins/utils/*.c libft/libft.a
// int main(int i, char **c, char **e)
//{
//	b_export(c, e);
//	return (0);
//}