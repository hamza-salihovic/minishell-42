/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 11:25:20 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/24 17:32:18 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Advances input pointer past consecutive whitespace characters
 * @details Skips spaces, tabs, and other whitespace until non-whitespace
 *          character or end of string encountered
 *
 * @param input Double pointer to input string (advanced past whitespace)
 * @return void
 *
 * @note Uses is_space() to identify whitespace characters
 * @see is_space(), handle_tokenization()
 */
static void	skip_whitespace(char **input)
{
	while (**input && is_space(**input))
	{
		(*input)++;
	}
}

/**
 * @brief Main tokenization loop processing input character by character
 * @details Iterates through input, identifies token types, delegates to
 *          appropriate handlers, accumulates error status
 *
 * @param token_list Double pointer to token list for appending
 * @param current_pos Double pointer to current input position (advanced)
 * @return true if any tokenization error occurred, false on success
 *
 * @note Skips whitespace between tokens automatically
 * @note Stops processing on first tokenization error
 * @note Delegates to specialized handlers based on character type
 * @see skip_whitespace(), handle_operator(), handle_quoted_string()
 */
static bool	handle_tokenization(t_token **token_list, char **current_pos)
{
	bool	error_flag;

	error_flag = false;
	while (**current_pos != '\0' && !error_flag)
	{
		skip_whitespace(current_pos);
		if (**current_pos == '\0')
			break ;
		if (is_operator(**current_pos))
		{
			if (handle_operator(token_list, current_pos) != 0)
				error_flag = true;
		}
		else if (is_quote(**current_pos))
		{
			if (handle_quoted_string(token_list, current_pos) != 0)
				error_flag = true;
		}
		else
		{
			if (handle_word(token_list, current_pos) != 0)
				error_flag = true;
		}
	}
	return (error_flag);
}

/**
 * @brief Converts input string into linked list of tokens
 * @details Creates working copy of input, tokenizes into list,
 *          handles cleanup on errors, returns complete token list
 *
 * @param input Null-terminated input string to tokenize
 * @return Head of token linked list, or NULL on error or empty input
 *
 * @note Creates temporary copy of input for safe processing
 * @note Frees all allocated memory on tokenization errors
 * @note Returns NULL for NULL input or allocation failures
 * @see handle_tokenization(), free_token_list(), track(ft_strdup()
 *
 * @code
 * t_token *tokens = parse_input_to_tokens("ls -la | grep .txt");
 * if (tokens) process_tokens(tokens);
 * @endcode
 */
t_token	*parse_input_to_tokens(const char *input)
{
	t_token	*token_list;
	bool	error_flag;
	char	*input_copy;
	char	*current_pos;

	if (!input)
		return (NULL);
	input_copy = track(ft_strdup(input));
	if (!input_copy)
		return (NULL);
	current_pos = input_copy;
	token_list = NULL;
	error_flag = handle_tokenization(&token_list, &current_pos);
	if (error_flag)
	{
		free_token_list(&token_list);
		w_free(input_copy);
		return (NULL);
	}
	w_free(input_copy);
	return (token_list);
}
