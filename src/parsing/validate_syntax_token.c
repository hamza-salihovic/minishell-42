/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_syntax_token.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 15:07:03 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/07 17:41:38 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

bool	validate_syntax(t_token **tokens)
{
	t_token	*current;

	current = *tokens;
	if (current->type == TOKEN_PIPE)
		return (false);
	while (current->next)
	{
		if (current->type == TOKEN_PIPE && current->next->type == TOKEN_PIPE)
			return (false);
		if (current->type == TOKEN_REDIR_IN || current->type == TOKEN_REDIR_OUT
			|| current->type == TOKEN_REDIR_APPEND
			|| current->type == TOKEN_REDIR_HEREDOC)
		{
			if (current->next && current->next->type != TOKEN_WORD)
				return (false);
		}
		current = current->next;
	}
	if (current->type == TOKEN_PIPE || current->type == TOKEN_REDIR_IN
		|| current->type == TOKEN_REDIR_OUT
		|| current->type == TOKEN_REDIR_APPEND
		|| current->type == TOKEN_REDIR_HEREDOC)
		return (false);
	return (true);
}
