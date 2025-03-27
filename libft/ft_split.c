/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/19 12:39:13 by hasaliho          #+#    #+#             */
/*   Updated: 2024/09/27 18:26:58 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	counter_strings(char const *s, char c)
{
	size_t	counter;
	bool	is_sub;

	counter = 0;
	is_sub = false;
	while (*s)
	{
		if (*s != c && !is_sub)
		{
			is_sub = true;
			counter++;
		}
		else if (*s == c)
			is_sub = false;
		s++;
	}
	return (counter);
}

static void	free_malloc(char **strings, size_t i)
{
	size_t		j;

	j = 0;
	while (j < i)
	{
		free(strings[j]);
		j++;
	}
}

static int	split_helper(char const **s, char c, char **strings, size_t *i)
{
	char const	*start_temp;
	size_t		len;

	len = 0;
	start_temp = *s;
	while (**s && **s != c)
	{
		(*s)++;
		len++;
	}
	strings[*i] = malloc(len + 1);
	if (!strings[*i])
	{
		free_malloc(strings, *i);
		return (-1);
	}
	ft_strlcpy(strings[*i], start_temp, len + 1);
	(*i)++;
	return (0);
}

char	**ft_split(char const *s, char c)
{
	size_t		i;
	char		**strings;

	i = 0;
	if (!s)
		return (NULL);
	strings = malloc ((counter_strings (s, c) + 1) * sizeof(char *));
	if (!strings)
		return (NULL);
	while (*s)
	{
		if (*s != c)
		{
			if (split_helper(&s, c, strings, &i) == -1)
			{
				free(strings);
				return (NULL);
			}
		}
		else
			s++;
	}
	strings[i] = NULL;
	return (strings);
}
