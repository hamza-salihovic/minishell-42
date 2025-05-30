/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_vars.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 19:22:17 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/31 00:12:54 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

/**
 * @brief Finds position of environment variable in array
 *
 * Searches env array for variable matching var name (up to '=' character).
 *
 * @param var Variable name to search for
 * @param env Array of environment variables to search
 * @return int Index of variable if found, -1 otherwise
 */
int	env_var_pos(char *var, const char **env)
{
	int	pos;
	int	var_length;

	pos = 0;
	var_length = ft_strlen(var);
	while (env[pos])
	{
		if (ft_strncmp(env[pos], var, var_length) == 0
			&& env[pos][var_length] == '=')
			return (pos);
		pos++;
	}
	return (-1);
}

/**
 * @brief Creates a formatted environment variable string
 * with current working directory.
 *
 * Retrieves the current working directory using getcwd()
 * and concatenates it with the provided variable prefix
 * (like "PWD=" or "OLDPWD="). Handles memory allocation
 * and error reporting.
 *
 * @param set_var The prefix string for the environment variable (e.g., "PWD=")
 * @return Newly allocated string with the format
 *         "set_var + current directory path", or NULL on error
 */
char	*get_pwd_var(char *set_var)
{
	char	*pwd_var;
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (!cwd)
		return (custom_perror("env_vars.c/59", NULL, ERROR), NULL);
	pwd_var = ft_strjoin(set_var, cwd);
	free(cwd);
	if (!pwd_var)
		return (std_error("env_vars.c/63", MEM_FAIL), NULL);
	return (pwd_var);
}

/**
 * @brief Updates an environment variable to a new value.
 *
 * Creates an argument array for the export built-in
 * to update an environment variable
 * with the provided value. If no value is provided, it
 * calls get_pwd_var to generate
 * one based on the current working directory.
 * Handles memory allocation and properly frees resources.
 *
 * @param set_var The environment variable name with equals sign (e.g., "PWD=")
 * @param pwd_var Preformatted environment variable string or NULL
 * @param env_ptr Pointer to the environment variables array
 * @return SUCCESS, or ERROR on failure
 */
int	update_env_var(char *set_var, char *pwd_var, char ***env_ptr)
{
	char	**pwd;
	int		export_res;

	pwd = ft_calloc(3, sizeof(char *));
	if (!pwd)
		return (std_error("env_vars.c/91", MEM_FAIL));
	pwd[0] = ft_strdup("export");
	if (!pwd[0])
	{
		free(pwd);
		return (std_error("env_vars.c/96", MEM_FAIL));
	}
	pwd[1] = pwd_var;
	if (!pwd[1])
		pwd[1] = get_pwd_var(set_var);
	if (!pwd[1])
		return (free_pointer_array((void **)pwd), ERROR);
	export_res = b_export(pwd, env_ptr);
	free_pointer_array((void **)pwd);
	return (export_res);
}
