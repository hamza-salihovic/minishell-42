/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   word_splitting.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/13 16:34:35 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/22 16:35:53 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

/**
 * Get the total count needed for reconstructed array
 * @param old_args Original argument array
 * @param split_parts New split parts array
 * @return Total count needed for new array old_count - 1 because
 * we replacing the original content, or -1 on error
 */
int	get_reconstruct_counter(char **old_args, char **split_parts)
{
	int	old_count;
	int	new_count;

	if (!old_args || !split_parts)
		return (0);
	old_count = 0;
	new_count = 0;
	while (old_args[old_count] && old_count < MAX_ARGS)
		old_count++;
	while (split_parts[new_count] && new_count < MAX_ARGS)
		new_count++;
	if (old_count + new_count > MAX_ARGS)
		return (-1);
	return (old_count - 1 + new_count);
}

/**
 * Create a new arguments array with the appropriate size
 * @param old_args Original argument array
 * @param split_parts Split parts to be inserted
 * @return New allocated array or NULL on failure
 */
static char	**create_new_args_array(char **old_args, char **split_parts)
{
	int	count;

	count = get_reconstruct_counter(old_args, split_parts);
	if (count <= MIN_WORD_COUNT || count == -1)
		return (NULL);
	return (track(ft_calloc(count + 1, sizeof(char *))));
}

/**
 * Copy argument segments into the result array with error handling
 * @param result Destination array
 * @param old_args Original arguments
 * @param split_parts Split parts to insert
 * @param split_index Index where splitting occurred
 * @return true on success, false on allocation failure
 * @note On failure, caller must free any allocated strings in result array
 */
static bool	copy_args_segments(char **result, char **old_args,
			char **split_parts, int split_index)
{
	int	j;
	int	k;

	j = 0;
	k = 0;
	while (old_args[j] && j < split_index)
	{
		result[j] = track(ft_strdup(old_args[j]));
		if (!result[j++])
			return (false);
	}
	while (split_parts[k])
	{
		result[j] = track(ft_strdup(split_parts[k++]));
		if (!result[j++])
			return (false);
	}
	while (old_args[++split_index])
	{
		result[j] = track(ft_strdup(old_args[split_index]));
		if (!result[j++])
			return (false);
	}
	return (true);
}

/**
 * Reconstruct the argument array by splitting one argument into multiple parts
 * @param src_command Pointer to the command structure
 * @param i Pointer to the index of the argument to split
 */
void	reconstruct_split(t_command **src_command, int *i)
{
	t_command	*curr;
	char		**split_parts;
	char		**result;

	if (!src_command || !*src_command || !i)
		return ;
	curr = *src_command;
	if (!curr->args || !curr->args[*i])
		return ;
	split_parts = split_unquoted_str(curr->args[*i]);
	if (!split_parts)
		return ;
	result = create_new_args_array(curr->args, split_parts);
	if (!result)
		return (free_string_array(split_parts));
	if (!copy_args_segments(result, curr->args, split_parts, *i))
	{
		free_string_array(result);
		free_string_array(split_parts);
		return ;
	}
	free_string_array(split_parts);
	free_string_array(curr->args);
	curr->args = result;
}
