/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment_setup.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/17 15:05:34 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/17 19:32:52 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Sets up basic environment variables required for shell operation.
 *
 * This function initializes essential environment variables including PWD,
 * PATH, SHELL, and SHLVL by calling their respective setter functions. If
 * any of the individual setter functions fail, the entire operation is
 * considered unsuccessful.
 *
 * @param env_ptr A pointer to a pointer to an array of environment strings.
 *                This triple pointer allows the function to modify the
 *                environment array itself, adding or updating variables
 *                as needed.
 *
 * @return SUCCESS (0) if all basic environment variables are set
 *         successfully, ERROR (1) if any setter function fails or if
 *         env_ptr is invalid.
 *
 * @note This function assumes that the environment array pointed to by
 *       env_ptr has been properly allocated and is modifiable.
 */
static int	set_basic_env(char ***env_ptr)
{
	if (!env_ptr || !*env_ptr)
		return (ERROR);
	if (set_pwd(env_ptr) == ERROR)
		return (ERROR);
	if (set_path(env_ptr) == ERROR)
		return (ERROR);
	if (set_shell(env_ptr) == ERROR)
		return (ERROR);
	if (set_shlvl(env_ptr) == ERROR)
		return (ERROR);
	return (SUCCESS);
}

/**
 * @brief Initializes and configures the shell's environment variables.
 *
 * This function creates a deep copy of the provided environment array and
 * then sets up basic environment variables required for proper shell
 * operation. It serves as the main entry point for environment
 * initialization in the minishell program.
 *
 * @param env The original environment array from the system, typically
 *            received from main()'s envp parameter. This array contains
 *            the initial environment variables in "KEY=value" format.
 * @param env_ptr A pointer to store the newly created environment array.
 *                This will be allocated and populated with a copy of the
 *                original environment plus any additional variables needed
 *                by the shell.
 *
 * @return SUCCESS (0) if the environment is successfully copied and
 *         configured, ERROR (1) if memory allocation fails, parameter
 *         validation fails, or basic environment setup encounters an error.
 *
 * @note The caller is responsible for freeing the allocated environment
 *       array stored in env_ptr when it is no longer needed. If this
 *       function fails, any partially allocated memory is automatically
 *       cleaned up.
 *
 * @see set_basic_env() for details on which environment variables are set
 * @see deep_copy_string_array() for the copying mechanism used
 */
int	setup_environment(char **env, char ***env_ptr)
{
	if (!env || !env_ptr)
		return (ERROR);
	*env_ptr = deep_copy_string_array((const char **)env);
	if (!*env_ptr)
		return (custom_error("creating environment failed", NULL, ERROR));
	if (set_basic_env(env_ptr) != SUCCESS)
	{
		free_pointer_array((void **)(*env_ptr));
		return (ERROR);
	}
	return (SUCCESS);
}
