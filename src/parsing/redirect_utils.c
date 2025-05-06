/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 14:38:26 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/06 10:40:32 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

bool is_redirection(t_token_type type)
{
    return (type == TOKEN_REDIR_IN || type == TOKEN_REDIR_OUT ||
            type == TOKEN_REDIR_APPEND || type == TOKEN_REDIR_HEREDOC);
}

t_redir *create_redir(t_token **token)
{
	t_redir	*redir;
	t_token *current;

	redir = ft_calloc(1, sizeof(t_redir));
	if (!redir)
		return (NULL);
	redir->type = (*token)->type;
	current = (*token)->next;
	if (!current || current->type != TOKEN_WORD)
	{
		free(redir);
		return (NULL);
	}
	redir->filename = ft_strdup(current->value);
	if (!redir->filename)
	{
		free(redir);
		return (NULL);
	}
	*token = current;
	redir->next = NULL;
	return (redir);
}

void add_redir(t_redir **redir_list, t_redir *new_redir)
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
