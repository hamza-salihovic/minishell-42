/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 13:28:45 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/31 00:12:42 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Removes an element from a string array
 *
 * Deletes the element at target_index and shifts remaining elements left.
 * Updates the array length. Does nothing if invalid indices or NULL array.
 *
 * @param env_ptr Triple pointer to string array to modify
 * @param length Pointer to current array length
 * @param target_index Index of element to remove
 * @note Array must be NULL-terminated
 */
static void	remove_env_entry(char ***env_ptr, int *length, int target_index)
{
	char	**env_array;
	int		shift_index;

	env_array = *env_ptr;
	if (!env_array || target_index < 0 || target_index >= *length)
		return ;
	if (env_array[target_index])
		free(env_array[target_index]);
	shift_index = target_index;
	while (shift_index < *length - 1)
	{
		env_array[shift_index] = env_array[shift_index + 1];
		shift_index++;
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
 * @param env_ptr Array of environment variables to modify
 * @return always SUCCESS
 * @note Invalid arguments are silently skipped
 */
int	b_unset(char **args, char ***env_ptr)
{
	int	arg_index;
	int	env_array_len;
	int	env_var_index;

	if (!args || !*args || !env_ptr || !*env_ptr || !**env_ptr)
		return (SUCCESS);
	arg_index = 1;
	env_array_len = count_array_elements((const void **)*env_ptr);
	while (args[arg_index])
	{
		env_var_index = env_var_pos(args[arg_index], (const char **)*env_ptr);
		remove_env_entry(env_ptr, &env_array_len, env_var_index);
		arg_index++;
	}
	return (SUCCESS);
}

//compilation cmd:
//make -C libft/
//cc src/built-ins/*.c src/built-ins/*/*.c libft/libft.a -o minishell -g
/*
fct:
int main(int a, char **b, char **c)
{
	char **b2 = ft_calloc(3, sizeof(char *));
	if (!b2)
	return (1);
	b2[0] = ft_strdup("unset");
	b2[1] = ft_strdup("SHLVL");
	b2[2] = NULL;
	
	char **c2 = deep_copy_string_array((const char **)c);
	b_env(c2);
	b_unset(b2, &c2);
	b_env(c2);
	free_pointer_array((void **)b2);
	free_pointer_array((void **)c2);
	return (0);
}
*/
