/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 13:28:45 by vpoka             #+#    #+#             */
/*   Updated: 2025/04/24 16:16:03 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/builtins.h"

static int	get_var_pos(char *var, const char **envp)
{
	int	pos;
	int	var_length;

	pos = 0;
	var_length = ft_strlen(var);
	while (envp[pos])
	{
		if (ft_strncmp(envp[pos], var, var_length) == 0)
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
 */
static void	delete_array_element(char ***envp, int *length, int target_index)
{
	char	**envp_copy;
	int		index;

	envp_copy = *envp;
	if (!envp_copy || target_index < 0 || target_index >= *length)
		return ;
	free(envp_copy[target_index]);
	index = target_index;
	while (index < *length - 1)
	{
		envp_copy[index] = envp_copy[index + 1];
		index++;
	}
	envp_copy[*length - 1] = NULL;
	(*length)--;
}

static int	get_envp_length(const char **envp)
{
	int	length;

	length = 0;
	while (envp && envp[length])
		length++;
	return (length);
}

/**
 * @brief Shell builtin to unset environment variables
 * 
 * Processes unset command arguments and removes matching env variables.
 * Skips invalid arguments. Currently returns 0 in all cases.
 * 
 * @param command Array containing command and arguments
 * @param envp Array of environment variables to modify
 * @return int Always returns 0
 * @note Implementation currently incomplete (commented code)
 */
int	b_unset(char **command, char **envp)
{
	int	pos;
	int	envp_length;

	if (!command || !*command || !envp || !*envp)
		return (0);
	if (ft_strncmp(command[0], "unset", 5) != 0)
		ft_putstr_fd("minishell: unset: not a unset command\n", STDERR_FILENO);
	pos = 1;
	envp_length = get_envp_length(envp);
	while (command[pos])
	{
		if (!getenv(command[pos]))
			break ;
		delete_array_element(&envp, &envp_length, /*get_var_pos()*/);
		pos++;
	}
	return (0);
}
