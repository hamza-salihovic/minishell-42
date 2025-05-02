/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 14:38:26 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/02 16:54:28 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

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

int create_redir_and_add(t_token **tokens, t_redir **redir_list)
{
	t_redir	*redir;
	t_token *current;

	current = *tokens;
	while (current && current->type != TOKEN_PIPE)
	{
		if(is_redirection(current->type))
		{
			redir = create_redir(&current);
			if (!redir)
				return (-1);
			add_redir(redir_list, redir);
			current = current->next;
		}
		else
			current = current->next;
	}
	return (1);
}
