/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_token.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/05 12:25:15 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/07 17:42:43 by hasaliho         ###   ########.fr       */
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
		return (EXIT_SUCCESS);
	type = identify_token_operator(input_ptr);
	if (type == TOKEN_NONE)
		return (EXIT_FAILURE);
	str = convert_token_type_to_string(type);
	if (!str)
		return (EXIT_FAILURE);
	new_token = create_token(str, type);
	if (!new_token)
		return (free(str), EXIT_FAILURE);
	token_lstadd_back(token_list, new_token);
	free(str);
	return (EXIT_SUCCESS);
}

char	*get_quote_ptr(char *input_ptr)
{
	char	quote_char;
	char	*ptr;

	quote_char = *input_ptr;
	ptr = input_ptr + 1;
	while (*ptr && *ptr != quote_char)
		ptr++;
	if (*ptr != quote_char)
	{
		ft_putstr_fd("minishell: syntax error: unclosed quote\n", 2);
		return (NULL);
	}
	return (ptr);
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
		return (EXIT_SUCCESS);
	start = *input_ptr;
	end = get_quote_ptr(start);
	if (!end)
		return (EXIT_FAILURE);
	while (!is_space(*end) && !is_operator(*end) && *end)
	{
		end++;
		if (is_quote(*end))
		{
			quote_char = *end;
			end = get_quote_ptr(end);
			if (!end)
				return (EXIT_FAILURE);
		}
	}
	len = (end - start);
	str_content = ft_substr(start, 0, len);
	if (!str_content)
		return (EXIT_FAILURE);
	if (!create_token_and_lstadd_back(str_content, TOKEN_WORD, token_list))
		return (free(str_content), EXIT_FAILURE);
	*input_ptr = end;
	return (free(str_content), EXIT_SUCCESS);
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
		return (EXIT_FAILURE);
	if (!create_token_and_lstadd_back(str_content, TOKEN_WORD, token_list))
		return (free(str_content), EXIT_FAILURE);
	*input_ptr = end;
	return (free(str_content), EXIT_SUCCESS);
}
