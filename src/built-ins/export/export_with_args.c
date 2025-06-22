/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_with_args.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 18:31:42 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/21 17:03:17 by vpoka            ###   ########.fr       */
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

	if (!env[env_index])
		return (ERROR);
	new_env_var = track(ft_strdup(arg));
	if (!new_env_var)
		return (ERROR);
	w_free(env[env_index]);
	env[env_index] = new_env_var;
	return (SUCCESS);
}

/**
 * @brief Creates an expanded environment array with additional capacity.
 *
 * Allocates a new environment array with space for two additional entries
 * beyond the original size. This function performs a shallow copy of the
 * existing environment variable pointers, transferring ownership of the
 * string pointers to the new array without duplicating the strings
 * themselves.
 *
 * @param env      Source environment array to copy from. Can be NULL, in
 *                 which case an empty array is created.
 * @param env_size Current number of environment variables in the source
 *                 array. Used to calculate the size of the new array.
 *
 * @return Returns a pointer to the newly allocated environment array on
 *         success, or NULL (cast as ERROR) on memory allocation failure.
 *
 * @note The returned array will have capacity for env_size + 2 entries,
 *       with the last entry being NULL-terminated.
 *
 * @warning The function performs shallow copying - the string pointers
 *          are transferred, not duplicated. Freeing strings from the
 *          original array after this operation may cause issues.
 */
static char	**create_expanded_env_array(char **env, int env_size)
{
	char	**new_env;
	int		env_var_index;

	new_env = track(ft_calloc(env_size + 2, sizeof(char *)));
	if (!new_env)
		return (NULL);
	env_var_index = 0;
	while (env && env[env_var_index])
	{
		new_env[env_var_index] = env[env_var_index];
		env_var_index++;
	}
	return (new_env);
}

/**
 * @brief Appends a new environment variable to the environment array.
 *
 * Creates an expanded environment array and adds the specified variable
 * as a new entry. The function counts existing variables, creates a new
 * array with additional capacity, copies the new variable string, and
 * updates the environment pointer to reference the new array. The
 * original environment array is freed after successful replacement.
 *
 * @param arg     Environment variable string to append in format
 *                "NAME=VALUE". Must not be NULL.
 * @param env_ptr Pointer to the environment array pointer. Must not be
 *                NULL. Will be updated to point to the new expanded array
 *                on success.
 *
 * @return Returns SUCCESS (0) on successful addition of the variable, or
 *         ERROR (1) on failure due to invalid parameters or memory
 *         allocation errors.
 *
 * @note The original environment array is freed and replaced with the
 *       new array containing the additional variable.
 *
 * @warning Passing NULL for either parameter will result in an error
 *          message being printed and ERROR being returned.
 *
 * @see create_expanded_env_array
 * @see count_array_elements
 */
static int	append_env_var(char *arg, char ***env_ptr)
{
	char	**updated_env;
	int		env_var_count;

	if (!env_ptr || !arg)
		return (std_error("export", FEW_ARGS), ERROR);
	env_var_count = count_array_elements((const void **)(*env_ptr));
	updated_env = create_expanded_env_array(*env_ptr, env_var_count);
	if (!updated_env)
		return (ERROR);
	updated_env[env_var_count - 2] = track(ft_strdup((const char *)arg));
	if (!updated_env[env_var_count - 2])
		return (ERROR);
	w_free(*env_ptr);
	*env_ptr = updated_env;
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
	var_name = track(ft_substr(arg, 0, (size_t)(delimiter_ptr - arg)));
	if (!var_name)
		return (ERROR);
	env_pos = env_var_pos(var_name, (const char **)*env_ptr);
	w_free(var_name);
	if (env_pos >= 0)
		return (overwrite_var(env_pos, arg, *env_ptr));
	return (append_env_var(arg, env_ptr));
}
