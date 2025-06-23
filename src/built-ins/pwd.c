/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 16:54:49 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/23 14:18:36 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Prints the current working directory to standard output.
 *
 * This function retrieves the current working directory using the PWD
 * environment variable or getcwd() as a fallback, then prints it to
 * standard output followed by a newline. The function handles memory
 * allocation for the directory string and ensures proper cleanup.
 *
 * @param env A null-terminated array of environment variable strings
 *            used to retrieve the current working directory. The array
 *            is searched for the PWD variable first, with getcwd() as
 *            a fallback if PWD is not found or invalid.
 *
 * @return Returns SUCCESS (0) if the current working directory was
 *         successfully retrieved and printed, or ERROR (1) if the
 *         directory could not be determined.
 *
 * @note This function uses tracked memory allocation through w_free()
 *       for automatic cleanup. The PWD environment variable takes
 *       precedence over getcwd() for consistency with shell behavior.
 *
 * @see get_cwd() For the underlying directory resolution logic
 * @see w_free() For memory management details
 */
int	b_pwd(const char **env)
{
	char	*current_dir;

	current_dir = get_cwd(env);
	if (!current_dir)
		return (ERROR);
	ft_putendl_fd(current_dir, STDOUT_FILENO);
	w_free(current_dir);
	return (SUCCESS);
}
