/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 10:38:26 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/22 11:55:14 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Deallocates a NULL-terminated string array and all its elements
 * @details Iterates through each string in the array, frees individual
 *          strings, then frees the array pointer itself
 *
 * @param array NULL-terminated array of strings to deallocate
 * @return void
 *
 * @note Safe with NULL input (no-op)
 * @note Array must be NULL-terminated for proper iteration
 * @see free_commands(), free_redir()
 */
void	free_string_array(char **array)
{
	int	i;

	if (!array)
		return ;
	i = 0;
	while (array[i])
	{
		w_free(array[i]);
		i++;
	}
	w_free(array);
}

/**
 * @brief Deallocates entire redirection linked list and resets pointer
 * @details Traverses redirection list, frees filename strings and node
 *          structures, then sets original pointer to NULL
 *
 * @param redir Double pointer to redirection list head (modified to NULL)
 * @return void
 *
 * @note Resets pointer to NULL after complete deallocation
 * @note Safe with NULL input or empty list
 * @see create_redir(), add_redir()
 */
void	free_redir(t_redir **redir)
{
	t_redir	*current;
	t_redir	*next_redir;

	if (!redir || !*redir)
		return ;
	current = *redir;
	while (current)
	{
		next_redir = current->next;
		if (current->filename)
			w_free(current->filename);
		w_free(current);
		current = next_redir;
	}
	*redir = NULL;
}

/**
 * @brief Deallocates entire command linked list with all associated data
 * @details Traverses command list, frees redirections, argument arrays,
 *          and command structures recursively
 *
 * @param cmd Head of command list to deallocate
 * @return void
 *
 * @note Recursively frees all nested data structures
 * @note Safe with NULL input (no-op)
 * @note Does not reset original pointer (caller responsibility)
 * @see free_redir(), free_string_array(), init_command()
 */
void	free_commands(t_command *cmd)
{
	t_command	*current;
	t_command	*next_cmd;

	if (!cmd)
		return ;
	current = cmd;
	while (current)
	{
		next_cmd = current->next;
		if (current->redirects)
			free_redir(&current->redirects);
		if (current->args)
			free_string_array(current->args);
		w_free(current);
		current = next_cmd;
	}
}
