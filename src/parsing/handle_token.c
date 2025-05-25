/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_token.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/05 12:25:15 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/25 13:58:59 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

/**
 * @brief Converts token type enumeration to corresponding string representation
 * @details Maps redirection and pipe token types to their shell operator strings.
 *          Returns allocated string that must be freed by caller.
 *
 * @param type Token type enumeration to convert (must be operator type)
 * @return Newly allocated string representation, or NULL if type is not supported
 *
 * @note Caller must free returned string to prevent memory leaks
 * @note Only handles operator token types (redirections and pipes)
 * @note Returns NULL for TOKEN_WORD and other non-operator types
 * @see handle_operator() for usage in token creation context
 *
 * @code
 * char *op_str = convert_token_type_to_string(TOKEN_REDIR_OUT);
 * // op_str contains ">" - must free when done
 * free(op_str);
 * @endcode
 */
static char    *convert_token_type_to_string(t_token_type type)
{
    char    *str;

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

/**
 * @brief Processes operator token from input stream and adds to token list
 * @details Identifies operator type from input, creates corresponding token with string value,
 *          and appends to token list. Advances input pointer past processed operator.
 *
 * @param token_list Double pointer to token list (modified by adding new token)
 * @param input_ptr Double pointer to current input position (advanced past operator)
 * @return EXIT_SUCCESS on successful processing, EXIT_FAILURE on error
 *
 * @note Advances input_ptr to position after processed operator
 * @note Performs memory cleanup on allocation failures
 * @note Returns early with success if input is at end
 * @see identify_token_operator(), create_token() for operator processing functions
 *
 * @code
 * if (handle_operator(&tokens, &input) != EXIT_SUCCESS) {
 *     // Error processing operator
 *     return EXIT_FAILURE;
 * }
 * @endcode
 */
int    handle_operator(t_token **token_list, char **input_ptr)
{
    t_token_type    type;
    t_token        *new_token;
    char        *str;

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

/**
 * @brief Locates the closing quote character matching the opening quote
 * @details Scans input from position after opening quote until matching closing quote.
 *          Validates quote pairing and reports syntax errors for unclosed quotes.
 *
 * @param input_ptr Pointer to opening quote character in input string
 * @return Pointer to matching closing quote, or NULL if quote is unclosed
 *
 * @note Prints error message to stderr for unclosed quotes
 * @note Returned pointer points to the closing quote character itself
 * @note Does not handle escaped quotes within quoted strings
 * @see handle_quoted_string() for usage in quote processing context
 *
 * @code
 * char *end_quote = get_quote_ptr(start_quote);
 * if (!end_quote) {
 *     // Unclosed quote error already reported
 *     return EXIT_FAILURE;
 * }
 * @endcode
 */
char    *get_quote_ptr(char *input_ptr)
{
    char    quote_char;
    char    *ptr;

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

/**
 * @brief Processes quoted string token including adjacent unquoted content
 * @details Extracts complete word token starting with quoted section and continuing
 *          through adjacent content until whitespace or operator. Handles nested quotes.
 *
 * @param token_list Double pointer to token list (modified by adding new token)
 * @param input_ptr Double pointer to current input position (advanced past processed content)
 * @return EXIT_SUCCESS on successful processing, EXIT_FAILURE on syntax error
 *
 * @note Advances input_ptr to position after complete word token
 * @note Handles consecutive quoted and unquoted sections as single token
 * @note Performs memory cleanup on allocation failures
 * @note Validates quote syntax and reports errors
 * @see get_quote_ptr(), create_token_and_lstadd_back() for quote processing functions
 *
 * @code
 * if (handle_quoted_string(&tokens, &input) != EXIT_SUCCESS) {
 *     // Quote syntax error or allocation failure
 *     return EXIT_FAILURE;
 * }
 * @endcode
 */
int    handle_quoted_string(t_token **token_list, char **input_ptr)
{
    char    *start;
    char    *end;
    char    *str_content;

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
    str_content = ft_substr(start, 0, end - start);
    if (!str_content)
        return (EXIT_FAILURE);
    if (!create_token_and_lstadd_back(str_content, TOKEN_WORD, token_list))
        return (free(str_content), EXIT_FAILURE);
    *input_ptr = end;
    return (free(str_content), EXIT_SUCCESS);
}

/**
 * @brief Processes unquoted word token from input stream
 * @details Extracts word characters until whitespace, quote, or operator encountered.
 *          Creates word token and advances input pointer past processed content.
 *
 * @param token_list Double pointer to token list (modified by adding new token)
 * @param input_ptr Double pointer to current input position (advanced past word)
 * @return EXIT_SUCCESS on successful processing, EXIT_FAILURE on allocation error
 *
 * @note Advances input_ptr to position after processed word
 * @note Stops at first whitespace, quote, or operator character
 * @note Performs memory cleanup on allocation failures
 * @see create_token_and_lstadd_back() for token creation and list management
 *
 * @code
 * if (handle_word(&tokens, &input) != EXIT_SUCCESS) {
 *     // Memory allocation failed
 *     return EXIT_FAILURE;
 * }
 * @endcode
 */
int    handle_word(t_token **token_list, char **input_ptr)
{
    char    *start;
    char    *end;
    char    *str_content;
    int        len;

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
