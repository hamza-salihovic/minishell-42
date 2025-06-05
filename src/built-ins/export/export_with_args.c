/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_with_args.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 18:31:42 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/05 15:45:45 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

/**
 * @brief Overwrites an existing environment variable with a new value.
 *
 * Takes the position of the variable in the environment array and replaces
 * it with a new string. The function creates a duplicate of the new value
 * to ensure proper memory management and frees the old environment variable
 * string before replacing it.
 *
 * @param env_index Position index of the variable in the env array to
 *                  replace. Must be a valid index within the environment
 *                  array bounds.
 * @param arg       New environment variable string in format "NAME=VALUE"
 *                  that will replace the existing variable at the specified
 *                  index.
 * @param env       Environment array to modify. The array element at
 *                  env_index will be freed and replaced with a copy of arg.
 *
 * @return Returns SUCCESS (0) on successful replacement, or ERROR (1) on
 *         memory allocation failure when duplicating the new value.
 *
 * @note The original string at env[env_index] is freed before replacement.
 *
 * @warning The env_index must be valid; no bounds checking is performed.
 *          Passing an invalid index leads to undefined behavior.
 */
static int	overwrite_var(int env_index, char *arg, char **env)
{
	char	*new_env_var;

	new_env_var = ft_strdup(arg);
	if (!new_env_var)
		return (std_error("export_with_args.c/84", MEM_FAIL));
	if (!env[env_index])
		return (ERROR);
	free(env[env_index]);
	env[env_index] = new_env_var;
	return (SUCCESS);
}

/**
 * @brief Adds a new environment variable to the environment array.
 *
 * Creates a new environment array with space for one additional variable,
 * copies all existing variables from the original array, appends the new
 * variable, and replaces the old array. The function handles proper memory
 * management by freeing the original array and updating the pointer to
 * reference the new expanded array.
 *
 * @param arg     New environment variable string to add in format
 *                "NAME=VALUE". This string will be duplicated and added
 *                to the environment.
 * @param env_ptr Pointer to the environment array pointer. The function
 *                modifies this to point to the newly allocated expanded
 *                array after freeing the original array.
 *
 * @return Returns SUCCESS (0) on successful addition, or ERROR (1) on
 *         memory allocation failure during array expansion or string
 *         duplication.
 *
 * @note The original environment array is freed and replaced with a new one.
 * @note The new array is null-terminated and properly sized.
 *
 * @warning On memory allocation failure, partially allocated memory is
 *          cleaned up but the original environment array remains unchanged.
 */
static int	append_env_var(char *arg, char ***env_ptr)
{
	char	**updated_env;
	int		env_var_index;

	updated_env = ft_calloc((count_array_elements((const void **)*env_ptr) + 2),
			sizeof(char *));
	if (!updated_env)
		return (std_error("export_with_args.c/120", MEM_FAIL));
	env_var_index = 0;
	while (env_ptr && *env_ptr && (*env_ptr)[env_var_index])
	{
		updated_env[env_var_index] = ft_strdup((*env_ptr)[env_var_index]);
		if (!updated_env[env_var_index])
		{
			free_pointer_array((void **)updated_env);
			return (std_error("export_with_args.c/128", MEM_FAIL));
		}
		env_var_index++;
	}
	updated_env[env_var_index] = ft_strdup((const char *)arg);
	if (!updated_env[env_var_index])
		return (std_error("export_with_args.c/134", MEM_FAIL));
	updated_env[env_var_index + 1] = NULL;
	free_pointer_array((void **)(*env_ptr));
	(*env_ptr) = updated_env;
	return (SUCCESS);
}

/**
 * @brief Sets an environment variable, creating or updating as needed.
 *
 * Parses the input argument to extract the variable name, checks if it
 * already exists in the environment, and either updates the existing
 * variable or adds it as a new one. The function handles proper memory
 * management throughout the process. Arguments without an equals sign are
 * silently ignored and considered successful.
 *
 * @param arg     Environment variable string to set in format "NAME=VALUE".
 *                If no '=' is present, the function returns SUCCESS without
 *                making any changes to the environment.
 * @param env_ptr Pointer to the environment array pointer. This may be
 *                modified to point to a new array if a variable is added.
 *
 * @return Returns SUCCESS (0) on successful operation or when no '=' is
 *         found in arg, or ERROR (1) on memory allocation failure during
 *         variable name extraction or environment modification.
 *
 * @note If the variable already exists, it will be overwritten with the
 *       new value.
 *
 * @warning Memory allocation failures during intermediate operations may
 *          leave the environment in its original state.
 *
 * @see overwrite_var
 * @see append_env_var
 * @see env_var_pos
 */
int	set_env_var(char *arg, char ***env_ptr)
{
	int		env_pos;
	char	*var_name;
	char	*delimiter_ptr;

	delimiter_ptr = ft_strchr(arg, '=');
	if (!delimiter_ptr)
		return (SUCCESS);
	var_name = ft_substr(arg, 0, (size_t)(delimiter_ptr - arg));
	if (!var_name)
		return (std_error("export_with_args.c/180", MEM_FAIL));
	env_pos = env_var_pos(var_name, (const char **)*env_ptr);
	free(var_name);
	if (env_pos >= 0)
		return (overwrite_var(env_pos, arg, *env_ptr));
	return (append_env_var(arg, env_ptr));
}
