/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_with_args.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 18:31:42 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/03 14:03:47 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/builtins.h"

/**
 * @brief Overwrites an existing environment variable with a new value
 * 
 * Takes the position of the variable in the environment array and replaces
 * it with a new string.
 * 
 * @param var_pos Position index of the variable in the env array
 * @param arg New environment variable string (format: NAME=VALUE)
 * @param env Environment array to modify
 * @return int 0 on success, error code on memory allocation failure
 */
static int	overwrite_var(int var_pos, char *arg, char **env)
{
	char	*new_env_str;

	new_env_str = ft_strdup(arg);
	if (!new_env_str)
		return (std_error("export: export_with_args.c/32", MEM_FAIL));
	free(env[var_pos]);
	env[var_pos] = new_env_str;
	return (0);
}

/**
 * @brief Adds a new environment variable to the environment array
 * 
 * Creates a new environment array with space for one additional variable,
 * copies all existing variables, adds the new one, and replaces the old array.
 * 
 * @param arg New environment variable string to add (format: NAME=VALUE)
 * @param env_ptr Pointer to the environment array
 * @return int 0 on success, error code on memory allocation failure
 */
static int	add_to_env(char *arg, char ***env_ptr)
{
	char	**new_env;
	int		str_index;

	new_env = ft_calloc((get_array_length((const void **)*env_ptr) + 2),
			sizeof(char *));
	if (!new_env)
		return (std_error("export: export_with_args.c/56", MEM_FAIL));
	str_index = 0;
	while (env_ptr[0][str_index])
	{
		new_env[str_index] = ft_strdup(env_ptr[0][str_index]);
		if (!new_env[str_index])
		{
			free_ptr_array((void **)new_env);
			return (std_error("export: export_with_args.c/64", MEM_FAIL));
		}
		str_index++;
	}
	new_env[str_index] = ft_strdup((const char *)arg);
	if (!new_env[str_index])
		return (std_error("export: export_with_args.c/70", MEM_FAIL));
	new_env[str_index + 1] = NULL;
	free_ptr_array((void **)(*env_ptr));
	(*env_ptr) = new_env;
	return (0);
}

/**
 * @brief Sets an environment variable, creating it if needed or updating if exists
 * 
 * Parses the input argument to extract the variable name, checks if it exists
 * in the environment, and either updates it or adds it as a new variable.
 * Ignores arguments without an equals sign.
 * 
 * @param arg Environment variable string to set (format: NAME=VALUE)
 * @param env_ptr Pointer to the environment array
 * @return int 0 on success, error code on memory allocation failure
 */
int	set_env_var(char *arg, char ***env_ptr)
{
	int		env_pos;
	char	*var;
	char	*equal;

	equal = ft_strchr(arg, '=');
	if (!equal)
		return (0);
	var = ft_substr(arg, 0, (size_t)(equal - arg));
	if (!var)
		return (std_error("export: export_with_args.c/99", MEM_FAIL));
	env_pos = get_var_pos(var, (const char **)*env_ptr);
	free(var);
	if (env_pos >= 0)
		return (overwrite_var(env_pos, arg, *env_ptr));
	return (add_to_env(arg, env_ptr));
}
