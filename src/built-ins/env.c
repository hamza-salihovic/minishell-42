/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 19:20:20 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/15 19:54:40 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Implements the env built-in command to display environment variables.
 *
 * This function prints all environment variables to standard output, one per
 * line. It performs validation on the input arguments to ensure proper usage
 * of the env command according to shell built-in specifications. The function
 * expects exactly one argument (the command name itself) and will return an
 * error if additional arguments are provided or if the environment is not
 * available.
 *
 * @param command A null-terminated array of strings representing the command
 *                and its arguments. The first element should be "env" and no
 *                additional arguments are expected for this implementation.
 * @param env A null-terminated array of strings representing the environment
 *            variables in the format "KEY=VALUE". Each string represents one
 *            environment variable that will be printed to standard output.
 *
 * @return Returns SUCCESS (0) if all environment variables are successfully
 *         printed, or an error code if validation fails or environment is
 *         unavailable.
 *
 * @note This function writes directly to STDOUT_FILENO using ft_putendl_fd,
 *       which automatically appends a newline character after each
 *       environment variable.
 *
 * @warning The function expects the command array to contain at least one
 *          element (the command name). Passing NULL or an empty array will
 *          result in an error.
 *
 * @see ft_putendl_fd
 * @see custom_error
 * @see std_error
 */
int	b_env(char **command, char **env)
{
	int	current_env_var;

	if (!env)
		return (custom_error("env", "missing environment", ERROR));
	if (!command || !command[0])
		return (std_error("env", FEW_ARGS));
	if (command[1])
		return (std_error("env", MANY_ARGS));
	current_env_var = 0;
	while (env[current_env_var])
	{
		ft_putendl_fd(env[current_env_var], STDOUT_FILENO);
		current_env_var++;
	}
	return (SUCCESS);
}

//int	main(int s, char **sa, char **env)
//{
//	b_env(env);
//	return (0);
//}
