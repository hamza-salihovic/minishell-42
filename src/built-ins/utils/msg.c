/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   msg.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 15:40:31 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/01 17:40:19 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/builtins.h"

/**
 * @brief Prints a standard error message to STDERR.
 * 
 * Constructs and prints an error message to the standard error stream.
 * The format is "minishell: [location]: [error description]".
 * 
 * @param location A string indicating where the error occurred (e.g., command
 *                 name). Can be NULL if no specific location is needed.
 * @param error    An integer code representing the specific error type (e.g.,
 *                 FAIL_MEM, MANY_ARGS).
 * @return Always returns 1 to indicate an error occurred.
 */
int	std_error(char *location, int error)
{
	int	fd;

	fd = STDERR_FILENO;
	ft_putstr_fd("minishell: ", fd);
	if (location)
	{
		ft_putstr_fd(location, fd);
		ft_putstr_fd(": ", fd);
	}
	if (error == FAIL_MEM)
		ft_putstr_fd("memory allocation failed\n", fd);
	else if (error == MANY_ARGS)
		ft_putstr_fd("too many arguments\n", fd);
	else
		ft_putstr_fd("error\n", fd);
	return (1);
}

int	custom_error(char *location, char *error_msg, int return_code)
{
	int	fd;

	fd = STDERR_FILENO;
	ft_putstr_fd("minishell :", fd);
	if (location)
	{
		ft_putstr_fd(location, fd);
		ft_putstr_fd(": ", fd);
	}
	if (error_msg)
		ft_putstr_fd(error_msg, fd);
	else
		ft_putstr_fd("error", fd);
	ft_putstr_fd("\n", fd);
	return (return_code);
}
