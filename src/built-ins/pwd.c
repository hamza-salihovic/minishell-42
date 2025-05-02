/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 16:54:49 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/02 14:34:21 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/builtins.h"

/**
 * @brief Prints the current working directory to standard output.
 *
 * This function implements the shell built-in 'pwd' command. It retrieves
 * the absolute pathname of the current working directory using getcwd()
 * and prints it to standard output, followed by a newline character.
 * If getcwd() fails, an error message is printed using custom_perror.
 *
 * @param void Takes no arguments.
 * @return int Returns 0 on successful printing of the directory.
 *             Returns 1 if getcwd() fails.
 */
int	b_pwd(void)
{
	char	*path;

	path = getcwd(NULL, 0);
	if (path)
	{
		printf("%s\n", path);
		free(path);
		return (0);
	}
	return (custom_perror("pwd", NULL, 1));
}
