/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 11:25:20 by hasaliho          #+#    #+#             */
/*   Updated: 2025/04/12 18:39:57 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static void	skip_whitespace(char **input)
{
	while (**input && (**input == ' ' || **input == '\t' || **input == '\n'
			|| **input == '\r' || **input == '\f' || **input == '\v'))
	{
		(*input)++;
	}
}

static bool	is_operator(char c)
{
	return ((c == '|' || c == '<' || c == '>'));
}

static bool	is_quote(char c)
{
	return (c == '\"' || c == '\'');
}

static bool	handle_tokenization(t_token **token_list, char **current_pos)
{
	bool	error_flag;

	error_flag = false;
	while (**current_pos != '\0' && !error_flag)
	{
		skip_whitespace(&current_pos);
		if (*current_pos == '\0')
			break ;
		if (is_operator(*current_pos))
			if (!handle_operator(&token_list, &current_pos))
				error_flag = true;
		else if (is_quote(*current_pos))
			if (!handle_quoted_string(&token_list, &current_pos))
				error_flag = true;
		else
			if (!handle_word(&token_list, &current_pos))
				error_flag = true;
	}
	return (error_flag);
}

t_token	*parse_input_to_tokens(const char *input)
{
	t_token		*token_list;
	bool		error_flag;
	const char	*current_pos;

	if (!input)
		return (NULL);
	current_pos = (char *)input;
	token_list = NULL;
	error_flag = handle_tokenization(&token_list, &current_pos);
	if (error_flag)
		return (NULL); // TO-DO:implement cleanup
	return (token_list);
}
