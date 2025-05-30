/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 19:20:20 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/31 00:12:36 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Prints all environment variables to stdout.
 * 
 * Iterates through the environment variables array and prints each one on a
 * new line. If env is NULL, prints an error message to stderr.
 * 
 * @param env Array of environment variable strings (NULL-terminated)
 * @return SUCCESS, or ERROR if env is NULL
 * @note Uses printf for output, which may be buffered
 */
int	b_env(char **env)
{
	int	current_env_var;

	if (!env)
		return (custom_error("env: env.c/30", "missing environment", ERROR));
	current_env_var = 0;
	while (env[current_env_var])
	{
		printf("%s\n", env[current_env_var]);
		current_env_var++;
	}
	return (SUCCESS);
}

//int	main(int s, char **sa, char **env)
//{
//	b_env(env);
//	return (0);
//}
