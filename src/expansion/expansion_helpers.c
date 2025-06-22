/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_helpers.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 06:31:37 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/19 06:41:16 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Checks if a specific position in a string is inside double quotes
 * @details Scans from start of string to given position, tracking quote states
 *          to determine if the position is within double-quoted context
 *
 * @param str The full string to analyze
 * @param pos The position to check (must be within str)
 * @return true if position is inside double quotes, false otherwise
 */
bool	is_position_in_double_quotes(char *str, char *pos)
{
	bool	is_single_quoted;
	bool	is_double_quoted;
	char	*current;

	is_single_quoted = false;
	is_double_quoted = false;
	current = str;
	if (!str || !pos || pos < str)
		return (false);
	while (current < pos)
	{
		if (*current == '\'' && !is_double_quoted)
			is_single_quoted = !is_single_quoted;
		else if (*current == '"' && !is_single_quoted)
			is_double_quoted = !is_double_quoted;
		current++;
	}
	return (is_double_quoted);
}

/**
 * @brief Validates redirection eligibility for variable expansion
 * @details Determines if a redirection structure contains expandable content
 *          by checking redirection type and filename presence. Heredoc
 *          redirections are excluded from expansion.
 *
 * @param curr_re Pointer to redirection structure to validate
 * @return 1 if expansion eligible, 0 if not expandable or NULL input
 *
 * @note Heredoc redirections (TOKEN_REDIR_HEREDOC) are never expanded
 * @note Requires non-NULL filename containing '$' characters
 * @note Uses is_dollar() for '$' detection with quote awareness
 * @see expander_loop() for usage in redirection processing
 *
 * @code
 * if (is_re_valid_for_expansion(redir))
 *     redir->filename = expand(redir->filename, env);
 * @endcode
 */
int	is_re_valid_for_expansion(t_redir *curr_re)
{
	return ((curr_re->type != TOKEN_REDIR_HEREDOC && curr_re->filename
			&& is_dollar(curr_re->filename)));
}

void	go_to_valid_dollar_pos(char **str)
{
	char	*dollar_pos;
	bool	is_single_quoted;
	bool	is_double_quoted;

	is_single_quoted = false;
	is_double_quoted = false;
	if (!str || !*str || !**str)
		return ;
	dollar_pos = *str;
	while (dollar_pos && *dollar_pos)
	{
		if (*dollar_pos == '\'' && !is_double_quoted)
			is_single_quoted = !is_single_quoted;
		else if (*dollar_pos == '"' && !is_single_quoted)
			is_double_quoted = !is_double_quoted;
		else if (*dollar_pos == '$' && !is_single_quoted
			&& (ft_isalpha(*(dollar_pos + 1)) || *(dollar_pos + 1) == '_'
				|| *(dollar_pos + 1) == '?'))
		{
			*str = ++dollar_pos;
			return ;
		}
		dollar_pos++;
	}
	*str = NULL;
}
