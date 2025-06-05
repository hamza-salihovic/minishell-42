/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_with_args.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 18:31:42 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/05 14:09:05 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

static char	*trim_value_spaces(char *var_name, char *delimiter_ptr)
{
	char	*trimmed_arg;
	char	*value;
	char	*key;

	if (!var_name || !delimiter_ptr)
		return (NULL);
	value = NULL;
	if (delimiter_ptr + 1)
	{
		value = ft_strtrim(delimiter_ptr + 1, " ");
		if (!value)
			return (NULL);
	}
	key = ft_strjoin(var_name, "=");
	if (!key)
	{
		if (value)
			free(value);
		return (NULL);
	}
	trimmed_arg = ft_strjoin(key, value);
	free(key);
	if (value)
		free(value);
	return (trimmed_arg);
}

/**
 * @brief Overwrites an existing environment variable with a new value
 *
 * Takes the position of the variable in the environment array and replaces
 * it with a new string.
 *
 * @param env_index Position index of the variable in the env array
 * @param arg New environment variable string (format: NAME=VALUE)
 * @param env Environment array to modify
 * @return int SUCCESS, or ERROR on memory allocation failure
 */
static int	overwrite_var(int env_index, char *arg, char **env)
{
	char	*new_env_var;

	new_env_var = ft_strdup(arg);
	if (!new_env_var)
		return (std_error("export_with_args.c/32", MEM_FAIL));
	free(env[env_index]);
	env[env_index] = new_env_var;
	return (SUCCESS);
}

/**
 * @brief Adds a new environment variable to the environment array
 *
 * Creates a new environment array with space for one additional variable,
 * copies all existing variables, adds the new one, and replaces the old array.
 *
 * @param arg New environment variable string to add (format: NAME=VALUE)
 * @param env_ptr Pointer to the environment array
 * @return int SUCCESS, or ERROR on memory allocation failure
 */
static int	append_env_var(char *arg, char ***env_ptr)
{
	char	**updated_env;
	int		env_var_index;

	updated_env = ft_calloc((count_array_elements((const void **)*env_ptr)
				+ 2), sizeof(char *));
	if (!updated_env)
		return (std_error("export_with_args.c/56", MEM_FAIL));
	env_var_index = 0;
	while (env_ptr && *env_ptr && (*env_ptr)[env_var_index])
	{
		updated_env[env_var_index] = ft_strdup((*env_ptr)[env_var_index]);
		if (!updated_env[env_var_index])
		{
			free_pointer_array((void **)updated_env);
			return (std_error("export_with_args.c/64", MEM_FAIL));
		}
		env_var_index++;
	}
	updated_env[env_var_index] = ft_strdup((const char *)arg);
	if (!updated_env[env_var_index])
		return (std_error("export_with_args.c/70", MEM_FAIL));
	updated_env[env_var_index + 1] = NULL;
	free_pointer_array((void **)(*env_ptr));
	(*env_ptr) = updated_env;
	return (SUCCESS);
}

/**
 * @brief Sets an environment variable, creating if needed / updating if exists
 *
 * Parses the input argument to extract the variable name, checks if it exists
 * in the environment, and either updates it or adds it as a new variable.
 * Ignores arguments without an equals sign.
 *
 * @param arg Environment variable string to set (format: NAME=VALUE)
 * @param env_ptr Pointer to the environment array
 * @return int SUCCESS, or ERROR on memory allocation failure
 */
int	set_env_var(char *arg, char ***env_ptr)
{
	int		env_pos;
	int		exit_code;
	char	*var_name;
	char	*delimiter_ptr;

	delimiter_ptr = ft_strchr(arg, '=');
	if (!delimiter_ptr)
		return (SUCCESS);
	var_name = ft_substr(arg, 0, (size_t)(delimiter_ptr - arg));
	if (!var_name)
		return (std_error("export_with_args.c/99", MEM_FAIL));
	env_pos = env_var_pos(var_name, (const char **)*env_ptr);
	arg = trim_value_spaces(var_name, delimiter_ptr);
	free(var_name);
	if (!arg)
		return (ERROR);
	if (env_pos >= 0)
		exit_code = overwrite_var(env_pos, arg, *env_ptr);
	else
		exit_code = append_env_var(arg, env_ptr);
	free(arg);
	return (exit_code);
}
