/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_token.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/05 12:25:15 by hasaliho          #+#    #+#             */
/*   Updated: 2025/04/13 13:17:46 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static char	*convert_token_type_to_string(t_token_type type)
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
		return (NULL);
	if (!str)
		return (NULL);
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
		return (-1);
	str = convert_token_type_to_string(type);
	if (!str)
		return (-1);
	new_token = create_token(str, type);
	if (!new_token)
		return (free(str), -1);
	token_lstadd_back(token_list, new_token);
	free(str);
	return (1);
}

int	handle_quoted_string(t_token **token_list, char **input_ptr)
{
	char	quote_char;
	char	*start;
	char	*end;
	char	*str_content;
	int		len;

	quote_char = **input_ptr;
	if (quote_char != '\'' && quote_char != '\"')
		return (0);
	start = *input_ptr;
	end = ft_strchr(start + 1, quote_char);
	if (!end)
	{
		ft_putstr_fd("minishell: syntax error: unclosed quote\n", 2);
		return (-1);
	}
	len = (end - start) + 1;
	str_content = ft_substr(start, 0, len);
	if (!str_content)
		return (-1);
	if (!create_token_and_lstadd_back(str_content, TOKEN_WORD, token_list))
		return (free(str_content), -1);
	*input_ptr = end + 1;
	return (free(str_content), 1);
}

int	handle_word(t_token **token_list, char **input_ptr)
{
	char	*start;
	char	*end;
	char	*str_content;
	int		len;

	start = *input_ptr;
	end = *input_ptr;
	while (*end && !is_space_quote_operator(*end))
		end++;
	len = end - start;
	str_content = ft_substr(start, 0, len);
	if (!str_content)
		return (-1);
	if (!create_token_and_lstadd_back(str_content, TOKEN_WORD, token_list))
		return (free(str_content), -1);
	*input_ptr = end;
	return (free(str_content), 1);
}
