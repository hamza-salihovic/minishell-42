/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   basic_environment_setters.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/17 19:19:06 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/17 19:30:25 by vpoka            ###   ########.fr       */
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
 * @see env_var_pos() For locating existing environment variables.
 */
int	set_shlvl(char ***env_ptr)
{
	char	*new_lvl;
	char	*shlvl_var;
	int		current_lvl;
	int		lvl_pos;
	int		exit_code;

	lvl_pos = env_var_pos("SHLVL", (const char **)*env_ptr);
	if (lvl_pos == -1)
		return (update_env_var(NULL, "SHLVL=1", env_ptr));
	current_lvl = ft_atoi((*env_ptr)[lvl_pos] + ft_strlen("SHLVL="));
	new_lvl = ft_itoa(current_lvl + 1);
	if (!new_lvl)
		return (std_error("environment setup", MEM_FAIL));
	shlvl_var = ft_strjoin("SHLVL=", new_lvl);
	free(new_lvl);
	if (!shlvl_var)
		return (std_error("environment setup", MEM_FAIL));
	exit_code = update_env_var(NULL, shlvl_var, env_ptr);
	free(shlvl_var);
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
	char	*shell_var;
	char	*cwd;
	int		exit_code;

	cwd = getcwd(NULL, 0);
	if (!cwd)
		return (std_error("environment setup", MEM_FAIL));
	minishell_exec = ft_strjoin(cwd, "/minishell");
	free(cwd);
	if (!minishell_exec)
		return (std_error("environment setup", MEM_FAIL));
	shell_var = ft_strjoin("SHELL=", minishell_exec);
	free(minishell_exec);
	if (!shell_var)
		return (std_error("environment setup", MEM_FAIL));
	exit_code = update_env_var(NULL, shell_var, env_ptr);
	free(shell_var);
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
	const char	*path_var = "PATH=/bin:/usr/bin:/usr/local/bin";
	int			exit_code;

	if (env_var_pos("PATH", (const char **)*env_ptr) >= 0)
		return (SUCCESS);
	exit_code = update_env_var(NULL, (char *)path_var, env_ptr);
	return (exit_code);
}
