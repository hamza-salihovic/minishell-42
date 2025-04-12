/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 11:25:20 by hasaliho          #+#    #+#             */
/*   Updated: 2025/04/12 17:17:31 by hasaliho         ###   ########.fr       */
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

t_token	*tokenize(const char *input)
{
	t_token		*token_list;
	bool		error_flag;
	const char	*current_pos;

	if (!input)
		return (NULL);
	error_flag = false;
	current_pos = (char *)input;
	token_list = NULL;
	while (*current_pos != '\0' && !error_flag)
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
	if (error_flag)
		return NULL;

	return (token_list);
}
