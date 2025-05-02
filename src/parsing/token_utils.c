/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 12:35:29 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/02 15:49:51 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

t_token_type	identify_token_operator(char **str)
{
	t_token_type	type;

	type = TOKEN_NONE;
	if (!*str || !**str)
		return (type);
	if (**str == '<' && (*str)[1] == '<')
		type = TOKEN_REDIR_HEREDOC;
	else if (**str == '>' && (*str)[1] == '>')
		type = TOKEN_REDIR_APPEND;
	else if (**str == '<')
		type = TOKEN_REDIR_IN;
	else if (**str == '>')
		type = TOKEN_REDIR_OUT;
	else if (**str == '|')
		type = TOKEN_PIPE;
	if (type == TOKEN_PIPE || type == TOKEN_REDIR_IN || type == TOKEN_REDIR_OUT)
		(*str)++;
	else if (type == TOKEN_REDIR_APPEND || type == TOKEN_REDIR_HEREDOC)
		*str += 2;
	return (type);
}

int	create_token_and_lstadd_back(char *content, t_token_type token_type,
		t_token **token_ls)
{
	t_token	*token;

	token = create_token(content, token_type);
	if (!token)
		return (-1);
	token_lstadd_back(token_ls, token);
	return (1);
}

t_token	*create_token(char *content, t_token_type token_type)
{
	t_token	*new_token;

	new_token = ft_calloc(1, sizeof(t_token));
	if (!new_token)
		return (NULL);
	new_token->value = ft_strdup(content);
	if (!new_token->value)
	{
		free(new_token);
		return (NULL);
	}
	new_token->type = token_type;
	new_token->next = NULL;
	return (new_token);
}

static t_token	*token_lstlast(t_token *tokens)
{
	if (!tokens)
		return (NULL);
	while (tokens->next != NULL)
		tokens = tokens->next;
	return (tokens);
}

void	token_lstadd_back(t_token **token_ls, t_token *new_token)
{
	t_token	*last;

	if (!new_token)
		return ;
	if (!*token_ls)
	{
		*token_ls = new_token;
	}
	else
	{
		last = token_lstlast(*token_ls);
		last->next = new_token;
	}
}
