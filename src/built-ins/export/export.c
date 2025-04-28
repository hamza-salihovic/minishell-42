/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 18:50:00 by vpoka             #+#    #+#             */
/*   Updated: 2025/04/28 17:38:57 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/builtins.h"

static bool	invalid_input(char **args)
{
	int	str_index;
	int	char_index;

	str_index = 1;
	while (args[str_index])
	{
		char_index = 0;
		while (args[str_index][char_index]
			&& args[str_index][char_index] != '=')
		{
			if (args[str_index][char_index] != '_'
				&& !ft_isalpha(args[str_index][char_index]))
			{
				if (char_index == 0 || !ft_isdigit(args[str_index][char_index]))
					return (true);
			}
			char_index++;
		}
		if (char_index == 0 && args[str_index][char_index] == '=')
			return (true);
		str_index++;
	}
	return (false);
}

int	b_export(char **args, char **envp)
{
	int	arg;

	if (!args || !*args || !envp)
		return (1);
	arg = 1;
	if (!args[arg])
	{
		print_all((const char **)envp);
		return (0);
	}
	if (invalid_input(args))
	{
		ft_putstr_fd("minishell: export: invalid input\n", STDERR_FILENO);
		return (1);
	}
	//does the wanted variable exits?
	//if yes, overwrite it.
	//otherwise, create a new variable
	//loop through all args
	return (0);
}

//comp: 
//make -C libft/
//cc src/built-ins/export/*.c src/built-ins/utils/*.c libft/libft.a
//int main(int i, char **c, char **e)
//{
//	b_export(c, e);
//	return (0);
//}