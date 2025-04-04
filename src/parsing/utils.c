/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 12:35:29 by hasaliho          #+#    #+#             */
/*   Updated: 2025/04/04 18:43:48 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

t_token_type	token_identifier(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == "|")
			return (TOKEN_PIPE);
		else if (str[i] == "<" && str[i + 1] == "<<")
			return (TOKEN_REDIR_HEREDOC);
		else if (str[i] == "<")
			return (TOKEN_REDIR_IN);
		else if (str[i] == ">" && str[i + 1] == ">>")
			return (TOKEN_REDIR_APPEND);
		else if (str[i] == ">")
			return (TOKEN_REDIR_OUT);
		else
			return (TOKEN_WORD);
	}
}

t_token	*create_token(char *content)
{
	t_token	*new_token;

	new_token = calloc(1, sizeof(t_token));
	if (!new_token)
		return (NULL);
	new_token->value = ft_strdup(content);
	if (!new_token->value)
	{
		free(new_token);
		return (NULL);
	}
	new_token->type = token_identifier(new_token->value); // TO-DO: make id
	new_token->next = NULL;
	return (new_token);
}
t_token	*token_lstlast(t_token *tokens)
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
