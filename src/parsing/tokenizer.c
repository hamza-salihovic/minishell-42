/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 11:25:20 by hasaliho          #+#    #+#             */
/*   Updated: 2025/04/04 19:33:03 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static void	free_split(char **split)
{
	int	i;

	i = 0;
	if (!split)
		return ;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}
t_token	*handle_operator(t_token **token_list, const char **input_ptr)
// for (|, <, >, <<, >>).
{
}

t_token	*tokenize(const char *input)
{
	t_token		*token_list;
	t_token		*new_token;
	bool		error_flag;
	const char	*current_pos;
	int			i;

	if (!input)
		return (NULL);
	error_flag = false;
	current_pos = input;
	token_list = NULL;
	while (*current_pos != '\0' && !error_flag)
	{
		/*
		// 1. Skip Whitespace
		skip_whitespace(&current_pos); // Advances current_pos
		// Check if we reached end after skipping whitespace
		if (*current_pos == '\0') {
			break ;
		}
		// 2. Try to handle different token types
		if (is_operator(current_pos)) {
			// Check if it's an operator start
			if (!handle_operator(&list_head, &current_pos)) {
					// handle_operator returns false on error (if possible)
					error_flag = true;
			}
		}
		else if (is_quote(*current_pos)) {
			// Check if it's a quote start
				if (!handle_quoted_string(&list_head,
						&current_pos)) {
					// handle_quoted_string returns false on unclosed quote error
					error_flag = true;
				}
		}
		else { // If not whitespace, operator, or quote,
			assume it's a word start
				if (!handle_word(&list_head, &current_pos)) {
					// handle_word returns false on error (e.g.,
						allocation failure)
					error_flag = true;
				}
		}
		// After one of the handlers runs (or fails),
			the loop condition
		// (*current_pos != '\0' && !error_flag) is checked again.
		// No 'continue' is needed.
		*/
		// skip_whitespace
		// handle_operator
		// handle_quoted_string
		// handle_word
		current_pos++;
	}
	return (token_list);
}
