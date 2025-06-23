/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   basic_environment_setters.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/17 19:19:06 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/23 14:05:26 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Sets or increments the SHLVL environment variable.
 *
 * This function manages the SHLVL (shell level) environment variable,
 * which tracks the nesting depth of shell instances. If SHLVL doesn't
 * exist, it creates it with value "1". If it exists, it increments
 * the current value by 1. This is essential for proper shell behavior
 * and helps prevent infinite shell recursion.
 *
 * @param env_ptr A triple pointer to the environment array. The pointer
 *                is used to modify the environment array in place, and
 *                may be reallocated if the array needs to grow.
 *
 * @return Returns SUCCESS (0) on successful operation, or ERROR (1) if
 *         memory allocation fails during the process.
 *
 * @note This function modifies the environment array and may reallocate
 *       it. The caller should use the updated env_ptr after this call.
 * @note Memory allocation failures are handled by std_error function
 *       which outputs appropriate error messages.
 *
 * @see update_env_var() For the underlying environment variable update.
 * @see get_env_var_value() For getting existing environment variables value.
 */
int	set_shlvl(char ***env_ptr)
{
	char	*current_lvl_str;
	char	*new_lvl_str;
	int		current_lvl;
	int		exit_code;

	current_lvl_str = get_env_var_value("SHLVL", (const char **)*env_ptr);
	if (!current_lvl_str)
		return (update_env_var("SHLVL", "1", env_ptr));
	current_lvl = ft_atoi(current_lvl_str);
	new_lvl_str = track(ft_itoa(current_lvl + 1));
	if (!new_lvl_str)
		return (ERROR);
	exit_code = update_env_var("SHLVL", new_lvl_str, env_ptr);
	w_free(new_lvl_str);
	return (exit_code);
}

/**
 * @brief Sets the SHELL environment variable to the current minishell path.
 *
 * This function constructs the absolute path to the minishell executable
 * by combining the current working directory with "/minishell" and sets
 * the SHELL environment variable to this path. This is important for
 * proper shell identification and behavior in the system.
 *
 * @param env_ptr A triple pointer to the environment array. The pointer
 *                is used to modify the environment array in place, and
 *                may be reallocated if the array needs to grow.
 *
 * @return Returns SUCCESS (0) on successful operation, or ERROR (1) if
 *         memory allocation fails or getcwd() fails.
 *
 * @note This function modifies the environment array and may reallocate
 *       it. The caller should use the updated env_ptr after this call.
 * @note Uses getcwd() to determine the current working directory, which
 *       may fail if the directory is deleted or permissions are denied.
 *
 * @see update_env_var() For the underlying environment variable update.
 * @see getcwd() For obtaining the current working directory.
 */
int	set_shell(char ***env_ptr)
{
	char	*minishell_exec;
	char	*cwd;
	int		exit_code;

	cwd = get_cwd((const char **)*env_ptr);
	if (!cwd)
		return (ERROR);
	minishell_exec = track(ft_strjoin(cwd, "/minishell"));
	w_free(cwd);
	if (!minishell_exec)
		return (ERROR);
	exit_code = update_env_var("SHELL", minishell_exec, env_ptr);
	w_free(minishell_exec);
	return (exit_code);
}

/**
 * @brief Sets the PWD environment variable to the current working directory.
 *
 * This function updates the PWD (Present Working Directory) environment
 * variable by delegating to the built-in cd command with "." as argument.
 * This approach ensures consistency with the cd command's behavior and
 * proper handling of PWD updates including OLDPWD management.
 *
 * @param env_ptr A triple pointer to the environment array. The pointer
 *                is used to modify the environment array in place, and
 *                may be reallocated if the array needs to grow.
 *
 * @return Returns SUCCESS (0) on successful operation, or the error code
 *         returned by b_cd() if the operation fails.
 *
 * @note This function modifies the environment array and may reallocate
 *       it. The caller should use the updated env_ptr after this call.
 * @note Uses the built-in cd command implementation, which handles both
 *       PWD and OLDPWD environment variables appropriately.
 *
 * @see b_cd() For the actual directory change and PWD update logic.
 * @see update_env_var() For the underlying environment variable update.
 */
int	set_pwd(char ***env_ptr)
{
	const char	*cd_cmd[3] = {"cd", ".", NULL};

	return (b_cd((char **)cd_cmd, env_ptr));
}

/**
 * @brief Sets the PATH environment variable if it doesn't already exist.
 *
 * This function checks if the PATH environment variable exists in the
 * environment array. If it doesn't exist, it sets PATH to a default
 * value containing standard system directories. If PATH already exists,
 * the function returns immediately without making changes.
 *
 * @param env_ptr A triple pointer to the environment array. The pointer
 *                is used to modify the environment array in place, and
 *                may be reallocated if the array needs to grow.
 *
 * @return Returns SUCCESS (0) if PATH already exists or is successfully
 *         set, or the error code from update_env_var() on failure.
 *
 * @note This function only sets PATH if it doesn't already exist, preserving
 *       any existing PATH configuration.
 * @note The default PATH includes /bin, /usr/bin, and /usr/local/bin which
 *       are standard directories for executable files on Unix systems.
 * @note This function modifies the environment array and may reallocate
 *       it. The caller should use the updated env_ptr after this call.
 *
 * @see env_var_pos() For checking if PATH already exists.
 * @see update_env_var() For the underlying environment variable update.
 */
int	set_path(char ***env_ptr)
{
	const char	*path_var = "/bin:/usr/bin:/usr/local/bin";
	int			exit_code;

	if (env_var_pos("PATH", (const char **)*env_ptr) >= 0)
		return (SUCCESS);
	exit_code = update_env_var("PATH", (char *)path_var, env_ptr);
	return (exit_code);
}
