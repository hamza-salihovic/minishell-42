/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 16:25:11 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/17 18:22:34 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Finds the index of an environment variable in the environment array.
 *
 * This function searches for the specified environment variable within the
 * provided environment array and returns its index position. If the variable
 * is not found or if invalid parameters are provided, appropriate error
 * handling is performed including error message output.
 *
 * @param env_var The name of the environment variable to search for.
 * @param env     The environment array to search within.
 *
 * @return The index position of the environment variable if found, or ERROR
 *         (1) if the variable is not found, environment is NULL, or if the
 *         environment variable name is NULL.
 *
 * @note This function outputs error messages to stderr when environment
 *       variables are not found.
 */
static int	find_env_var_index(char *env_var, char **env)
{
	int	env_var_index;

	if (!env)
		return (custom_error("cd", "environment not found", ERROR));
	if (!env_var)
		return (custom_error("cd", "missing environment variable", ERROR));
	env_var_index = env_var_pos(env_var, (const char **)env);
	if (env_var_index == -1)
	{
		ft_putstr_fd("minishell: cd: ", STDERR_FILENO);
		ft_putstr_fd(env_var, STDERR_FILENO);
		ft_putendl_fd(" not set", STDERR_FILENO);
		return (ERROR);
	}
	return (env_var_index);
}

/**
 * @brief Resolves the target path for the cd command based on input arguments.
 *
 * This function determines the actual directory path to change to based on
 * the provided path argument. It handles special cases such as changing to
 * the HOME directory (when path is NULL) and changing to the previous
 * directory (when path is "-"). The function updates the oldpwd flag to
 * indicate whether the previous directory is being accessed.
 *
 * @param oldpwd A pointer to a boolean flag that will be set to true if
 *               the previous directory (OLDPWD) is being accessed, false
 *               otherwise.
 * @param path   The path argument provided to the cd command. Can be NULL
 *               (for HOME directory) or "-" (for previous directory).
 * @param env    The environment array containing environment variables.
 *
 * @return A pointer to the resolved path string, or NULL if the required
 *         environment variable cannot be found or resolved.
 *
 * @note When path is NULL, the function resolves to the HOME directory.
 *       When path is "-", it resolves to the OLDPWD directory and sets
 *       the oldpwd flag to true.
 */
static char	*resolve_path(bool *oldpwd, char *path, char **env)
{
	int	env_index;

	env_index = -1;
	if (!path)
		env_index = find_env_var_index("HOME", env);
	else if (ft_strncmp(path, "-", 2) == 0)
	{
		env_index = find_env_var_index("OLDPWD", env);
		*oldpwd = true;
	}
	if (env_index > -1)
	{
		if (env_index == ERROR)
			return (NULL);
		return (ft_strchr(env[env_index], '=') + 1);
	}
	return (path);
}

/**
 * @brief Changes the current working directory to the specified path.
 *
 * This function performs the actual directory change operation using the
 * system chdir() function. It first resolves the target path using the
 * resolve_path helper function, then attempts to change to that directory.
 * If the path represents the previous directory (OLDPWD), it outputs the
 * path to stdout after successful directory change.
 *
 * @param path The target directory path to change to. Can be NULL, "-",
 *             or an absolute/relative path.
 * @param env  The environment array containing environment variables
 *             needed for path resolution.
 *
 * @return SUCCESS (0) if the directory change is successful, or ERROR (-1)
 *         if path resolution fails or the chdir() system call fails.
 *
 * @note When changing to the previous directory (OLDPWD), the resolved
 *       path is printed to stdout after successful directory change.
 */
static int	change_directory(char *path, char **env)
{
	bool	oldpwd;

	oldpwd = false;
	path = resolve_path(&oldpwd, path, env);
	if (!path)
		return (ERROR);
	if (chdir((const char *)path) == -1)
		return (custom_perror("cd", path, ERROR));
	if (oldpwd)
		ft_putendl_fd(path, STDOUT_FILENO);
	return (SUCCESS);
}

/**
 * @brief Implements the cd builtin command for the minishell.
 *
 * This function implements the cd (change directory) builtin command,
 * handling argument validation, directory changes, and environment
 * variable updates. It supports changing to the home directory (no args),
 * changing to a specific directory, and changing to the previous directory
 * using "-". The function updates both PWD and OLDPWD environment
 * variables after successful directory changes.
 *
 * @param args    An array of command arguments where args[0] is "cd" and
 *                args[1] is the optional target directory path.
 * @param env_ptr A pointer to the environment array pointer, allowing
 *                modification of environment variables.
 *
 * @return SUCCESS (0) if the directory change and environment updates are
 *         successful, or ERROR (1) if validation fails, directory change
 *         fails, or environment variable updates fail.
 *
 * @note The function validates that no more than one argument is provided
 *       (excluding the command name). It updates OLDPWD to the previous
 *       working directory and PWD to the new working directory.
 * @note Memory allocated for storing the old PWD value is properly freed
 *       in case of errors during directory change.
 */
int	b_cd(char **args, char ***env_ptr)
{
	char	*old_pwd;

	if (!args || !args[0] || !env_ptr)
		return (std_error("cd", FEW_ARGS));
	if (args[1] && args[2])
		return (std_error("cd", MANY_ARGS));
	old_pwd = get_pwd_var("OLDPWD=");
	if (!old_pwd)
		return (ERROR);
	if (change_directory(args[1], *env_ptr) == ERROR)
	{
		free(old_pwd);
		return (ERROR);
	}
	if (update_env_var("OLDPWD=", old_pwd, env_ptr) == ERROR)
	{
		free(old_pwd);
		return (ERROR);
	}
	free(old_pwd);
	return (update_env_var("PWD=", NULL, env_ptr));
}

// cmp:
// make -C libft/
// cc src/built-ins/cd.c src/built-ins/export/*.c
// src/built-ins/utils/*.c libft/libft.a -o minishell -g
/*
fct:
int	main(int i, char **c, char **env)
{
	char	**envc;
	int		res;

	(void)i;
	envc = deep_copy_string_array((const char **)env);
	res = b_cd(c, &envc);
	free_pointer_array((void **)envc);
	return (res);
}
*/
