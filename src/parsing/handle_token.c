/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_token.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/05 12:25:15 by hasaliho          #+#    #+#             */
/*   Updated: 2025/04/12 16:39:31 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static char	*token_operator_to_str(t_token_type type)
{
	char	*str;

	if (type == TOKEN_REDIR_APPEND)
		str = ft_strdup(">>");
	else if (type == TOKEN_REDIR_HEREDOC)
		str = ft_strdup("<<");
	else if (type == TOKEN_REDIR_OUT)
		str = ft_strdup(">");
	else if (type == TOKEN_REDIR_IN)
		str = ft_strdup("<");
	else if (type == TOKEN_PIPE)
		str = ft_strdup("|");
	else
		return (NULL); // This shouldn't happen
	if (!str)
		return (NULL); // Memory allocation failure
	return (str);
}

int	handle_operator(t_token **token_list, char **input_ptr)
{
	t_token_type	type;
	t_token			*new_token;
	char			*str;

	if (!**input_ptr)
		return (0);
	type = identify_token_operator(input_ptr);
	if (type == TOKEN_NONE)
		return (0);
	str = token_operator_to_str(type);
	if (!str)
		return (0);
	new_token = create_token(str, type);
	if (!new_token)
		return (free(str), 0);
	token_lstadd_back(token_list, new_token);
	free(str);
	return (1);
}

int	handle_quoted_string(t_token **token_list, char **input_ptr)
{
	//"" and ''
}

int	handle_word(t_token **token_list, char **input_ptr)
{
	// just word
}
