/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 14:38:26 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/24 16:59:39 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Determines if token type represents redirection operator
 * @details Checks token type against all four redirection operators:
 *          input, output, append, and heredoc
 *
 * @param type Token type enumeration to check
 * @return true if redirection type, false otherwise
 *
 * @note Covers all redirection operators: <, >, >>, <<
 * @see create_redir(), process_redirection()
 */
bool	is_redirection(t_token_type type)
{
	return (type == TOKEN_REDIR_IN || type == TOKEN_REDIR_OUT
		|| type == TOKEN_REDIR_APPEND || type == TOKEN_REDIR_HEREDOC);
}

/**
 * @brief Creates redirection node from operator and filename tokens
 * @details Allocates redirection structure, extracts type from operator
 *          token and filename from next word token
 *
 * @param token Double pointer to redirection operator token (advanced)
 * @return Newly allocated redirection node, or NULL on error
 *
 * @note Validates that filename token follows operator token
 * @note Advances token pointer to filename token on success
 * @note Caller must free returned structure
 * @see ft_calloc(), track(ft_strdup(), add_redir()
 */
t_redir	*create_redir(t_token **token)
{
	t_redir	*redir;
	t_token	*current;

	redir = track(ft_calloc(1, sizeof(t_redir)));
	if (!redir)
		return (NULL);
	redir->type = (*token)->type;
	current = (*token)->next;
	if (!current || current->type != TOKEN_WORD)
	{
		w_free(redir);
		return (NULL);
	}
	redir->filename = track(ft_strdup(current->value));
	if (!redir->filename)
	{
		w_free(redir);
		return (NULL);
	}
	*token = current;
	redir->is_ambiguous_re = false;
	redir->next = NULL;
	return (redir);
}

/**
 * @brief Appends redirection to end of redirection linked list
 * @details Traverses to list tail and links new redirection, or sets as
 *          head if list is empty
 *
 * @param redir_list Double pointer to redirection list head
 * @param new_redir Redirection node to append to list
 * @return void
 *
 * @note Safe with NULL inputs (no-op)
 * @note Sets new redirection as head if list is empty
 * @note Maintains linked list integrity during insertion
 * @see create_redir(), process_redirection()
 */
void	add_redir(t_redir **redir_list, t_redir *new_redir)
{
	t_redir	*current;

	if (!redir_list || !new_redir)
		return ;
	if (!*redir_list)
	{
		*redir_list = new_redir;
		return ;
	}
	current = *redir_list;
	while (current->next)
		current = current->next;
	current->next = new_redir;
}
