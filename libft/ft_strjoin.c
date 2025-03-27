/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/14 17:05:40 by hasaliho          #+#    #+#             */
/*   Updated: 2024/09/22 10:49:37 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	i;
	size_t	k;
	char	*str_j;
	size_t	len;

	if (!s1 || !s2)
		return (NULL);
	len = ft_strlen(s1) + ft_strlen(s2);
	str_j = malloc(len + 1);
	if (!str_j)
		return (NULL);
	i = 0;
	while (s1[i])
	{
		str_j[i] = s1[i];
		i++;
	}
	k = 0;
	while (s2[k])
		str_j[i++] = s2[k++];
	str_j[i] = '\0';
	return (str_j);
}
