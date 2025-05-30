/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   message.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 15:40:31 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/31 00:12:57 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

/**
 * @brief Prints a standard error message to STDERR.
 * 
 * Constructs and prints an error message to the standard error stream.
 * The format is "minishell: [location]: [error description]".
 * 
 * @param location A string indicating where the error occurred (e.g., command
 *                 name). Can be NULL if no specific location is needed.
 * @param error    An integer code representing the specific error type (e.g.,
 *                 MEM_FAIL, MANY_ARGS, FEW_ARGS).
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
	if (error == MEM_FAIL)
		ft_putstr_fd("memory allocation failed\n", fd);
	else if (error == MANY_ARGS)
		ft_putstr_fd("too many arguments\n", fd);
	else if (error == FEW_ARGS)
		ft_putstr_fd("not enough arguments\n", fd);
	else
		ft_putstr_fd("error\n", fd);
	return (1);
}

/**
 * @brief Prints a custom error message to STDERR.
 *
 * Constructs and prints a custom error message to the standard error stream.
 * The format is "minishell: [location]: [error_msg]\n". If `error_msg` is
 * NULL, "error" is printed instead.
 *
 * @param location A string indicating where the error occurred. Can be NULL.
 * @param error_msg The specific error message string. Can be NULL.
 * @param return_code The integer value to be returned by the function.
 * @return The value specified by `return_code`.
 */
int	custom_error(char *location, char *error_msg, int return_code)
{
	int	fd;

	fd = STDERR_FILENO;
	if (location)
	{
		ft_putstr_fd("minishell: ", fd);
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

/**
 * @brief Prints a custom error message using perror to STDERR.
 * 
 * Constructs a prefix "minishell: [location]: " and prints it to STDERR
 * if `location` is not NULL. Then calls `perror` with `custom_str`,
 * appending the system error message corresponding to the current `errno`.
 * 
 * @param location A string indicating where the error occurred. Can be NULL.
 * @param custom_str The custom string to pass to `perror`.
 * @param return_code The integer value to be returned by the function.
 * @return The value specified by `return_code`.
 * @note The output depends on the current value of `errno`.
 */
int	custom_perror(char *location, char *custom_str, int return_code)
{
	int	fd;

	fd = STDERR_FILENO;
	if (location)
	{
		ft_putstr_fd("minishell: ", fd);
		ft_putstr_fd(location, fd);
		ft_putstr_fd(": ", fd);
	}
	if (custom_str)
	{
		ft_putstr_fd(custom_str, fd);
		ft_putstr_fd(": ", fd);
	}
	ft_putstr_fd(strerror(errno), fd);
	ft_putstr_fd("\n", fd);
	return (return_code);
}
