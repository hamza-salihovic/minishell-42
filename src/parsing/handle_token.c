/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_token.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/05 12:25:15 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/24 17:11:16 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Converts token type enumeration to corresponding string literal
 * @details Maps redirection and pipe token types to their shell operator
 *          string representations for token creation
 *
 * @param type Token type enumeration value
 * @return Newly allocated string containing operator, or NULL on error
 *
 * @note Returns NULL for unrecognized or word token types
 * @note Caller must free returned string
 * @see track(ft_strdup(), handle_operator()
 */
static char	*convert_token_type_to_string(t_token_type type)
{
	char	*str;

	if (type == TOKEN_REDIR_APPEND)
		str = track(ft_strdup(">>"));
	else if (type == TOKEN_REDIR_HEREDOC)
		str = track(ft_strdup("<<"));
	else if (type == TOKEN_REDIR_OUT)
		str = track(ft_strdup(">"));
	else if (type == TOKEN_REDIR_IN)
		str = track(ft_strdup("<"));
	else if (type == TOKEN_PIPE)
		str = track(ft_strdup("|"));
	else
		return (NULL);
	if (!str)
		return (NULL);
	return (str);
}

/**
 * @brief Processes shell operator at input position and creates token
 * @details Identifies operator type, advances input pointer, creates token
 *          with appropriate type and string value
 *
 * @param token_list Double pointer to token list for appending
 * @param input_ptr Double pointer to current input position (advanced)
 * @return EXIT_SUCCESS on successful processing, EXIT_FAILURE on error
 *
 * @note Returns success immediately if at end of input
 * @note Advances input_ptr past processed operator
 * @note Frees temporary string after token creation
 * @see identify_token_operator(), create_token(), token_lstadd_back()
 */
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
		return (w_free(str), EXIT_FAILURE);
	token_lstadd_back(token_list, new_token);
	w_free(str);
	return (EXIT_SUCCESS);
}

/**
 * @brief Finds closing quote matching opening quote at input position
 * @details Advances through input until matching quote character found,
 *          handling quote pairing validation
 *
 * @param input_ptr Pointer to opening quote character
 * @return Pointer to closing quote, or NULL if unclosed
 *
 * @note Prints syntax error message for unclosed quotes
 * @note Assumes input_ptr points to valid quote character
 * @see handle_quoted_string(), is_quote()
 */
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
		set_exit_status(2);
		ft_putstr_fd("minishell: syntax error: unclosed quote\n", 2);
		return (NULL);
	}
	return (ptr);
}

/**
 * @brief Processes quoted string and adjacent unquoted content as token
 * @details Handles quote pairing, extends token to include adjacent
 *          non-whitespace content, creates single word token
 *
 * @param token_list Double pointer to token list for appending
 * @param input_ptr Double pointer to current input position (advanced)
 * @return EXIT_SUCCESS on successful processing, EXIT_FAILURE on error
 *
 * @note Extends token beyond quotes to include adjacent content
 * @note Handles nested quote pairs within extended token
 * @note Advances input_ptr past entire processed token
 * @see get_quote_ptr(), create_token_and_lstadd_back()
 */
int	handle_quoted_string(t_token **token_list, char **input_ptr)
{
	char	*start;
	char	*end;
	char	*str_content;

	start = *input_ptr;
	end = get_quote_ptr(start);
	if (!end)
		return (EXIT_FAILURE);
	while (*end && !is_space(*end) && !is_operator(*(end++)))
	{
		if (is_quote(*end))
		{
			end = get_quote_ptr(end);
			if (!end)
				return (EXIT_FAILURE);
		}
	}
	str_content = track(ft_substr(start, 0, end - start));
	if (!str_content)
		return (EXIT_FAILURE);
	if (!create_token_and_lstadd_back(str_content, TOKEN_WORD, token_list))
		return (w_free(str_content), EXIT_FAILURE);
	*input_ptr = end;
	return (w_free(str_content), EXIT_SUCCESS);
}

/**
 * @brief Processes unquoted word token from input stream
 * @details Advances through input until whitespace, quote, or operator
 *          encountered, creating word token from collected characters
 *
 * @param token_list Double pointer to token list for appending
 * @param input_ptr Double pointer to current input position (advanced)
 * @return EXIT_SUCCESS on successful processing, EXIT_FAILURE on error
 *
 * @note Stops at first whitespace, quote, or operator character
 * @note Creates TOKEN_WORD type for all unquoted sequences
 * @note Advances input_ptr past processed word
 * @see is_space_quote_operator(), create_token_and_lstadd_back()
 */
int	handle_word(t_token **token_list, char **input_ptr)
{
	char	*start;
	char	*end;
	char	*str_content;
	int		len;

	start = *input_ptr;
	end = *input_ptr;
	while (*end && !is_space(*end) && !is_operator(*(end)))
	{
		if (is_quote(*end))
		{
			end = get_quote_ptr(end);
			if (!end)
				return (EXIT_FAILURE);
		}
		end++;
	}
	len = end - start;
	str_content = track(ft_substr(start, 0, len));
	if (!str_content)
		return (EXIT_FAILURE);
	if (!create_token_and_lstadd_back(str_content, TOKEN_WORD, token_list))
		return (w_free(str_content), EXIT_FAILURE);
	*input_ptr = end;
	return (w_free(str_content), EXIT_SUCCESS);
}
