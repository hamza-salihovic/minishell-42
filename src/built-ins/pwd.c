/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 16:54:49 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/19 20:50:31 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Prints the current working directory to standard output.
 *
 * This function implements the shell built-in 'pwd' command. It retrieves
 * the absolute pathname of the current working directory using getcwd()
 * and prints it to standard output, followed by a newline character.
 * If getcwd() fails, an error message is printed using custom_perror.
 *
 * @param void Takes no arguments.
 * @return SUCCESS on successful printing of the directory.
 *             Returns ERROR if getcwd() fails.
 */
int	b_pwd(void)
{
	char	*current_dir;

	current_dir = getcwd(NULL, 0);
	if (!current_dir)
		return (custom_perror("pwd", NULL), ERROR);
	ft_putendl_fd(current_dir, STDOUT_FILENO);
	free(current_dir);
	return (SUCCESS);
}
