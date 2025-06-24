/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_syntax_token.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 15:07:03 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/24 17:32:33 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Validates shell command syntax against token sequence rules
 * @details Checks for invalid operator sequences, missing filenames,
 *          and proper command structure according to shell grammar
 *
 * @param tokens Double pointer to token list head
 * @return true if syntax is valid, false if violations found
 *
 * @note Rejects commands starting with pipe operator
 * @note Rejects consecutive pipe operators
 * @note Requires filename after redirection operators
 * @note Rejects commands ending with operators
 * @see parse_command(), is_redirection()
 *
 * @code
 * t_token *tokens = tokenize("ls | grep .txt");
 * if (validate_syntax(&tokens)) parse_command(&tokens);
 * @endcode
 */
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
