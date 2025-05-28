/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 14:12:18 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/28 14:24:15 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Detects expandable dollar signs in string based on quote context
 * @details Scans string for '$' characters that are eligible for variable
 *          expansion. Single quotes prevent expansion while double quotes
 *          allow it.
 *
 * @param str Input string to analyze (must be null-terminated)
 * @return 1 if expandable '$' found, 0 if no expansion needed or NULL input
 *
 * @note Single-quoted sections disable expansion entirely
 * @note Double-quoted sections preserve expansion capability
 * @see expand() for expansion logic implementation
 *
 * @code
 * is_dollar("$HOME");          // Returns 1
 * is_dollar("'$HOME'");        // Returns 0 (single quoted)
 * is_dollar("\"$HOME\"");      // Returns 1 (double quoted)
 * @endcode
 */
int	is_dollar(char *str)
{
	bool	is_single_quoted;

	if (!str)
		return (0);
	is_single_quoted = false;
	while (*str)
	{
		if (*str == '\'')
		{
			is_single_quoted = !is_single_quoted;
		}
		else if (*str == '$' && !is_single_quoted)
		{
			return (1);
		}
		str++;
	}
	return (0);
}

int	is_re_valid_for_expansion(t_redir *curr_re)
{
	return ((curr_re->type != TOKEN_REDIR_HEREDOC && curr_re->filename
			&& is_dollar(curr_re->filename)));
}
