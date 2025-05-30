/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_processor.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/21 19:18:54 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/27 15:47:16 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

/**
 * @brief Skips over quoted sections in a string.
 *
 * This function processes single and double quotes in a string and keeps
 * track of the current quote state. It determines how many characters to
 * skip when processing quotes by iterating through consecutive quote
 * characters and updating the quote state accordingly.
 *
 * @param quote_type Pointer to a char that tracks the current quote state.
 *                   The value '\0' means not currently in quotes, while
 *                   '\'' or '\"' indicates the type of quote currently
 *                   being processed.
 * @param str        The string to process, starting at the current position.
 *                   Must be a valid null-terminated string.
 *
 * @return The number of characters to skip, representing the length of the
 *         quoted section that was processed.
 *
 * @note This function modifies the quote_type parameter to reflect the
 *       current quoting state after processing.
 * @note The function only processes consecutive quote characters at the
 *       beginning of the provided string position.
 */
static int	skip_quotes(char *quote_type, char *str)
{
	int	char_index;

	char_index = 0;
	while ((str[char_index] == '\'' || str[char_index] == '\"'))
	{
		if (*quote_type == '\0')
			*quote_type = str[char_index];
		else if (str[char_index] != *quote_type)
			break ;
		else
			*quote_type = '\0';
		char_index++;
	}
	return (char_index);
}

/**
 * @brief Removes quotes from a string while preserving quoted content.
 *
 * This function processes a string and removes any single or double quotes
 * while preserving the content between them. It handles proper quote
 * pairing and maintains correct quoting context throughout the string.
 * The function modifies the original string in-place by shifting
 * characters and then creates a new properly sized string.
 *
 * @param str_ptr Pointer to a string pointer that will be modified. The
 *                original string memory is freed and replaced with a new
 *                allocation containing the quote-free version. If str_ptr
 *                is NULL or points to NULL, the function returns without
 *                performing any operations.
 *
 * @note The function will free the original string memory and allocate a
 *       new string using ft_strdup. The caller is responsible for ensuring
 *       the original string was properly allocated.
 * @note The function preserves the content between matching quotes while
 *       removing the quote characters themselves.
 * @warning The original string pointer becomes invalid after this function
 *          completes successfully. Always use the updated pointer value.
 */
void	remove_quotes(char **str_ptr)
{
	char	*new_delimiter;
	char	*delimiter;
	char	quote_type;
	int		char_index;

	if (!str_ptr || !(*str_ptr))
		return ;
	delimiter = *str_ptr;
	quote_type = '\0';
	char_index = 0;
	while (*delimiter)
	{
		char_index += skip_quotes(&quote_type, delimiter + char_index);
		if (!delimiter[char_index])
			break ;
		if (char_index > 0)
			*delimiter = delimiter[char_index];
		delimiter++;
	}
	*delimiter = '\0';
	new_delimiter = ft_strdup(*str_ptr);
	free(*str_ptr);
	*str_ptr = new_delimiter;
}
