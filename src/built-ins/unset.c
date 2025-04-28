/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 13:28:45 by vpoka             #+#    #+#             */
/*   Updated: 2025/04/28 15:05:03 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/builtins.h"

/**
 * @brief Finds position of environment variable in array
 *
 * Searches envp array for variable matching var name (up to '=' character).
 *
 * @param var Variable name to search for
 * @param envp Array of environment variables to search
 * @return int Index of variable if found, -1 otherwise
 */
static int	get_var_pos(char *var, const char **envp)
{
	int	pos;
	int	var_length;

	pos = 0;
	var_length = ft_strlen(var);
	while (envp[pos])
	{
		if (ft_strncmp(envp[pos], var, var_length) == 0
			&& envp[pos][var_length] == '=')
			return (pos);
		pos++;
	}
	return (-1);
}

/**
 * @brief Removes an element from a string array
 *
 * Deletes the element at target_index and shifts remaining elements left.
 * Updates the array length. Does nothing if invalid indices or NULL array.
 *
 * @param envp Triple pointer to string array to modify
 * @param length Pointer to current array length
 * @param target_index Index of element to remove
 * @note Array must be NULL-terminated
 */
static void	delete_array_element(char ***envp, int *length, int target_index)
{
	char	**env_array;
	int		index;

	env_array = *envp;
	if (!env_array || target_index < 0 || target_index >= *length)
		return ;
	free(env_array[target_index]);
	index = target_index;
	while (index < *length - 1)
	{
		env_array[index] = env_array[index + 1];
		index++;
	}
	env_array[*length - 1] = NULL;
	(*length)--;
}

/**
 * @brief Shell builtin to unset environment variables
 *
 * Processes unset command arguments and removes matching env variables.
 * Skips invalid arguments. Currently returns 0 in all cases.
 *
 * @param args Array containing command and arguments
 * @param envp Array of environment variables to modify
 * @return int Always returns 0
 * @note Invalid arguments are silently skipped
 */
int	b_unset(char **args, char ***envp)
{
	int	pos;
	int	envp_length;
	int	envp_position;

	if (!args || !*args || !envp || !*envp || !**envp)
		return (0);
	pos = 1;
	envp_length = get_array_length((const void **)*envp);
	while (args[pos])
	{
		envp_position = get_var_pos(args[pos], (const char **)*envp);
		delete_array_element(envp, &envp_length, envp_position);
		pos++;
	}
	return (0);
}

//compilation cmd:
//make -C libft/
//cc src/built-ins/utils/*.c
//src/built-ins/env.c
//src/built-ins/unset.c
//libft/libft.a
//-o minishell
//
//int main(int a, char **b, char **c)
//{
//	char **b2 = ft_calloc(3, sizeof(char *));
//	if (!b2)
//		return (1);
//	b2[0] = ft_strdup("unset");
//	b2[1] = ft_strdup("SHLVL");
//	b2[2] = NULL;
//
//	char **c2 = duplicate_str_array((const char **)c);
//	b_env(c2);
//	b_unset(b2, &c2);
//	b_env(c2);
//	free_ptr_array((void **)b2);
//	free_ptr_array((void **)c2);
//	return (0);
//}