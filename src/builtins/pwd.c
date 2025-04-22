/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 16:54:49 by vpoka             #+#    #+#             */
/*   Updated: 2025/04/22 19:20:53 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/builtins.h"

/**
 * @brief Prints the current working directory to standard output
 *
 * This function implements the shell built-in 'pwd' command.
 * It displays the absolute pathname of the current working directory.
 *
 * @return int Returns 0 on success, non-zero on failure
 */
int	b_pwd(void)
{
	char	*path;

	path = getcwd(NULL, 0);
	printf("%s\n", path);
	if (path)
		free(path);
	if (errno != 0)
		return (1);
	return (0);
}
