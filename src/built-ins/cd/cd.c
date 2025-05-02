/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 16:25:11 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/02 13:48:25 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/builtins.h"

int	b_cd(char **args, char ***env_ptr)
{
	if (!args || !args[0] || !args[1])
		return (std_error("cd", FEW_ARGS));
	if (args[2])
		return (std_error("cd", MANY_ARGS));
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
