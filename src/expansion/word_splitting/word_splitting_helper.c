/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   word_splitting_helper.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/20 12:42:15 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/24 17:02:54 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

/**
 * Count unquoted words in a string using a prebuilt quote map for efficiency
 * @param str The string to analyze
 * @param quote_map Prebuilt quote state map
 * @return Number of words found
 */
static int	count_words_with_map(const char *str,
								const t_quote_state *quote_map)
{
	int		word_count;
	int		pos;
	bool	inside_word;

	if (!str || !quote_map)
		return (0);
	word_count = 0;
	pos = 0;
	inside_word = false;
	while (str[pos])
	{
		if (is_word_boundary(str[pos], quote_map, pos))
		{
			inside_word = false;
		}
		else if (!inside_word)
		{
			inside_word = true;
			word_count++;
		}
		pos++;
	}
	return (word_count);
}

/**
 * Extract words from string using quote map for efficiency
 * @param str The string to extract words from
 * @param quote_map Prebuilt quote state map
 * @param result Array to store extracted words
 */
static void	extract_words_with_map(const char *str,
									const t_quote_state *quote_map,
									char **result)
{
	int	i;
	int	k;
	int	start;

	if (!str || !quote_map || !result)
		return ;
	i = 0;
	k = 0;
	while (str[i])
	{
		while (str[i] && is_word_boundary(str[i], quote_map, i))
			i++;
		if (!str[i])
			break ;
		start = i;
		while (str[i] && !is_word_boundary(str[i], quote_map, i))
			i++;
		result[k++] = track(ft_substr(str, start, i - start));
	}
}

/**
 * Split a string into words, considering quoted sections as single units
 * Uses optimized quote map for consistent performance
 * @param str The string to split
 * @return Array of strings, or NULL on failure
 */
char	**split_unquoted_str(char *str)
{
	t_quote_state	*quote_map;
	char			**result;
	int				word_count;

	if (!str || *str == '\0')
		return (NULL);
	quote_map = build_quote_map(str);
	if (!quote_map)
		return (NULL);
	word_count = count_words_with_map(str, quote_map);
	if (word_count == 0)
	{
		w_free(quote_map);
		return (NULL);
	}
	result = track(ft_calloc(word_count + 1, sizeof(char *)));
	if (!result)
	{
		w_free(quote_map);
		return (NULL);
	}
	extract_words_with_map(str, quote_map, result);
	w_free(quote_map);
	return (result);
}
