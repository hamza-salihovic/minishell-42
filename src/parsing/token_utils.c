/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 12:35:29 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/24 17:12:08 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Identifies shell operator type at string position and advances
 * @details Examines characters to determine operator type, advances string
 *          pointer past operator, returns corresponding token type
 *
 * @param str Double pointer to input string (advanced past operator)
 * @return Token type enumeration, or TOKEN_NONE if no operator found
 *
 * @note Advances string pointer by 1 for single-char operators
 * @note Advances string pointer by 2 for double-char operators
 * @note Returns TOKEN_NONE for unrecognized sequences
 * @see handle_operator(), convert_token_type_to_string()
 */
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

/**
 * @brief Creates token with content and type, appends to token list
 * @details Combines token creation and list insertion into single operation
 *          for convenience and error handling
 *
 * @param content String content for token value
 * @param token_type Type enumeration for token
 * @param token_ls Double pointer to token list for appending
 * @return 1 on success, -1 on token creation failure
 *
 * @note Handles both token creation and list insertion atomically
 * @note Returns error if token creation fails
 * @see create_token(), token_lstadd_back()
 */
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

/**
 * @brief Creates new token with specified content and type
 * @details Allocates token structure, duplicates content string,
 *          sets type and initializes next pointer to NULL
 *
 * @param content String content for token value
 * @param token_type Type enumeration for token
 * @return Newly allocated token, or NULL on allocation failure
 *
 * @note Caller must free returned token with free_token()
 * @note Sets next pointer to NULL for safe list operations
 * @see ft_calloc(), track(ft_strdup(), free_token()
 */
t_token	*create_token(char *content, t_token_type token_type)
{
	t_token	*new_token;

	new_token = track(ft_calloc(1, sizeof(t_token)));
	if (!new_token)
		return (NULL);
	new_token->value = track(ft_strdup(content));
	if (!new_token->value)
	{
		w_free(new_token);
		return (NULL);
	}
	new_token->type = token_type;
	new_token->next = NULL;
	return (new_token);
}

/**
 * @brief Finds last token in linked list
 * @details Traverses token list to find tail node for list operations
 *
 * @param tokens Head of token list to traverse
 * @return Pointer to last token, or NULL if list is empty
 *
 * @note Returns NULL for empty list input
 * @see token_lstadd_back()
 */
static t_token	*token_lstlast(t_token *tokens)
{
	if (!tokens)
		return (NULL);
	while (tokens->next != NULL)
		tokens = tokens->next;
	return (tokens);
}

/**
 * @brief Appends token to end of token linked list
 * @details Traverses to list tail and links new token, or sets as head
 *          if list is empty
 *
 * @param token_ls Double pointer to token list head
 * @param new_token Token to append to list
 * @return void
 *
 * @note Safe with NULL new_token input (no-op)
 * @note Sets new token as head if list is empty
 * @note Maintains linked list integrity during insertion
 * @see token_lstlast(), create_token_and_lstadd_back()
 */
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
