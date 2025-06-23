/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 12:53:32 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/22 12:00:10 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

/**
 * Create a quote state map for efficient quote checking
 * @param str The string to analyze
 * @return Array of quote states for each position, or NULL on failure
 */
t_quote_state	*build_quote_map(const char *str)
{
	int				len;
	t_quote_state	*quote_map;
	bool			in_single;
	bool			in_double;
	int				i;

	if (!str)
		return (NULL);
	len = ft_strlen(str);
	quote_map = track(ft_calloc(len, sizeof(t_quote_state)));
	if (!quote_map)
		return (NULL);
	in_single = false;
	in_double = false;
	i = -1;
	while (++i < len)
	{
		if (str[i] == '\'' && !in_double)
			in_single = !in_single;
		else if (str[i] == '"' && !in_single)
			in_double = !in_double;
		quote_map[i].in_single_quotes = in_single;
		quote_map[i].in_double_quotes = in_double;
	}
	return (quote_map);
}

/**
 * Fast quote checking using prebuilt quote map
 * @param quote_map Prebuilt quote state map
 * @param pos Position to check
 * @return true if position is quoted, false otherwise
 */
bool	is_position_quoted_fast(const t_quote_state *quote_map, int pos)
{
	if (!quote_map || pos < 0)
		return (false);
	return (quote_map[pos].in_single_quotes || quote_map[pos].in_double_quotes);
}

/**
 * Check if a character at given position represents a word boundary
 * @param c Character to check
 * @param quote_map Quote state map
 * @param pos Position in string
 * @return true if it's a word boundary, false otherwise
 */
bool	is_word_boundary(char c, const t_quote_state *quote_map, int pos)
{
	return (is_space(c) && !is_position_quoted_fast(quote_map, pos));
}
