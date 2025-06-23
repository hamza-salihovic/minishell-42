/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quotes_remover.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 14:51:39 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/22 16:37:56 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Advances string position past quote characters while tracking quote
 *        state
 * @details Processes single and double quote transitions to maintain proper
 *          quote context. Handles quote toggling logic where matching quotes
 *          close quote sections.
 *
 * @param quote_type Pointer to current quote state tracker ('\0' = no quotes,
 *                   '\'' or '"' = active quote)
 * @param str Input string starting at current processing position (must be
 *            null-terminated)
 * @return Number of consecutive quote characters processed from current
 *         position
 *
 * @note Modifies quote_type state based on quote matching rules
 * @see remove_quotes() for usage context
 *
 * @code
 * char quote_state = '\0';
 * int skipped = skip_quotes(&quote_state, "\"hello");
 * // Returns 1, quote_state = '"'
 * @endcode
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
 * @brief Strips quote characters from string while preserving quoted content
 * @details Performs in-place quote removal by shifting characters and
 *          reallocating memory. Maintains quote context tracking to handle
 *          nested and mixed quote types correctly.
 *
 * @param str_ptr Double pointer to target string (must point to malloc'd
 *                memory or NULL)
 * @return void
 *
 * @note Original string memory is freed and replaced with new allocation
 * @note Caller retains ownership of final string - must free when done
 * @note Function is safe with NULL input (no-op)
 * @see skip_quotes() for quote processing logic
 *
 * @code
 * char *str = track(ft_strdup("'hello' \"world\"");
 * remove_quotes(&str);  // str becomes "hello world"
 * w_free(str);
 * @endcode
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
	new_delimiter = track(ft_strdup(*str_ptr));
	w_free(*str_ptr);
	*str_ptr = new_delimiter;
}
