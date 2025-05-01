/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 16:25:11 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/01 19:53:23 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/builtins.h"

static int	validate_input(char **args)
{
	if (!args || !args[0])
		return (1);
	if (args[1] && args[2])
		return (std_error("cd", MANY_ARGS));
	return (0);
}

int	b_cd(char **args, char ***env_ptr)
{
	if (validate_input(args))
		return (1);
	if (chdir((const char *)args[1]) != 0)
		return (custom_perror("cd", args[1], 1));
	return (0);
}

//cmp:
//make -C libft/
//cc src/built-ins/cd/*.c src/built-ins/utils/*.c libft/libft.a -o minishell -g
/*
fct:
int main(int i, char **c, char **envp)
{
	(void)i;
	return (b_cd(c, &envp));
}
*/
