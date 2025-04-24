/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 19:20:20 by vpoka             #+#    #+#             */
/*   Updated: 2025/04/22 23:39:02 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/builtins.h"

/**
 * @brief Prints all environment variables to stdout.
 * 
 * Iterates through the environment variables array and prints each one on a
 * new line. If envp is NULL, prints an error message to stderr.
 * 
 * @param envp Array of environment variable strings (NULL-terminated)
 * @return int 0 on success, 1 if envp is NULL
 * @note Uses printf for output, which may be buffered
 */
int	b_env(char **envp)
{
	int	pos;

	if (!envp)
	{
		ft_putstr_fd("minishell: env: missing envp\n", STDERR_FILENO);
		return (1);
	}
	pos = 0;
	while (envp[pos])
	{
		printf("%s\n", envp[pos]);
		pos++;
	}
	return (0);
}

//int	main(int s, char **sa, char **envp)
//{
//	b_env(envp);
//	return (0);
//}
