/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   msg.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 15:40:31 by vpoka             #+#    #+#             */
/*   Updated: 2025/04/30 16:07:03 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/builtins.h"

/**
 * @brief Prints a memory allocation error message to stderr.
 * 
 * This function prints a standardized error message indicating a memory
 * allocation failure. It prefixes the message with "minishell: ". If
 * location is provided, it includes that information in the message.
 * 
 * @param location Optional string indicating where the error occurred.
 *                         Can be NULL.
 * @return Always returns 1 to signify an error state.
 */
int	mem_error(char *location)
{
	int	fd;

	fd = STDERR_FILENO;
	ft_putstr_fd("minishell: ", fd);
	if (location)
	{
		ft_putstr_fd(location, fd);
		ft_putstr_fd(": ", fd);
	}
	ft_putstr_fd("memory allocation failed\n", fd);
	return (1);
}
