/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 16:25:11 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/02 14:13:02 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/builtins.h"

/**
 * @brief Change the current working directory.
 *
 * Handles the 'cd' built-in command. It expects exactly one argument,
 * which is the path to the directory to change to.
 * Errors are reported for incorrect argument counts or if chdir fails.
 *
 * @param args Array of strings where args[0] is "cd" and args[1] is the
 *             target directory path.
 * @return 0 on success, non-zero on failure (e.g., invalid arguments,
 *         chdir error).
 */
int	b_cd(char **args)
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
