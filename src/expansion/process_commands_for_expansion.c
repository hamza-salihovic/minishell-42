/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_commands_for_expansion.c                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 09:34:16 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/21 14:58:34 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Removes empty arguments from command args array
 * @details Shifts array elements left to fill gaps created by empty strings
 *
 * @param args Pointer to args array to compact
 * @param index Starting index for the removal operation
 */
static void	remove_empty_arg(char **args, int index)
{
	int	j;

	free(args[index]);
	j = index;
	while (args[j])
	{
		args[j] = args[j + 1];
		j++;
	}
}

/**
 * @brief Processes a single argument for expansion and quote removal
 * @details Handles variable expansion, empty string removal, word splitting,
 *          and quote removal for one command argument
 *
 * @param curr Pointer to current command being processed
 * @param i Pointer to current argument index (may be modified)
 * @param env Environment variables array for expansion
 */
static void	process_single_arg(t_command **curr, int *i, const char **env)
{
	if (is_dollar((*curr)->args[*i]))
		(*curr)->args[*i] = expand((*curr)->args[*i], env);
	if ((*curr)->args[*i] && ft_strlen((*curr)->args[*i]) == 0)
	{
		remove_empty_arg((*curr)->args, *i);
	}
	else
	{
		reconstruct_split(curr, i);
		if ((*curr)->args[*i])
			remove_quotes(&(*curr)->args[*i]);
		(*i)++;
	}
}

/**
 * @brief Processes all arguments of a single command
 * @details Iterates through command arguments, applying expansion and
 *          quote removal to each
 *
 * @param curr Pointer to current command being processed
 * @param env Environment variables array for expansion
 * @return SUCCESS (0) on success, ERROR (1) on failure
 */
int	process_command_args(t_command **curr, const char **env)
{
	int	i;

	i = 0;
	while ((*curr)->args && (*curr)->args[i])
	{
		process_single_arg(curr, &i, env);
		if (!(*curr)->args)
			return (ERROR);
	}
	return (SUCCESS);
}

/**
 * @brief Processes all redirections of a single command
 * @details Iterates through command redirections, applying expansion and
 *          quote removal to filenames where appropriate
 *
 * @param curr Current command being processed
 * @param env Environment variables array for expansion
 * @return SUCCESS (0) on success, ERROR (1) on ambiguous redirect
 * or other failure
 */
int	process_command_redirections(t_command *curr, const char **env)
{
	t_redir	*curr_re;

	curr_re = curr->redirects;
	while (curr_re)
	{
		if (is_re_valid_for_expansion(curr_re))
			curr_re->filename = expand(curr_re->filename, env);
		if (validate_redir_filename(curr_re) == ERROR)
		{
			g_exit_status = 1;
			return (ERROR);
		}
		if (curr_re->type != TOKEN_REDIR_HEREDOC)
			remove_quotes(&curr_re->filename);
		curr_re = curr_re->next;
	}
	return (SUCCESS);
}
