/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/10 11:41:25 by hasaliho          #+#    #+#             */
/*   Updated: 2024/09/20 19:38:27 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	unsigned char	ch;
	size_t			i;
	unsigned char	*p;

	i = 0;
	ch = (unsigned char)c;
	p = (unsigned char *)s;
	while (n > i)
	{
		if (ch == p[i])
			return ((void *)(p + i));
		i++;
	}
	return (NULL);
}

/*
#include <stdio.h>

int main(void)
{
    char str[] = "Hello, World!";
    char search_char = 'o';  // Character to search for
    char *result;

    // Searching for the character in the string
    result = ft_memchr(str, search_char, 14);

    if (result != NULL)
        printf("Found '%c' at INDEX: %ld\n", search_char, result - str);
    else
        printf("'%c' not found\n", search_char);

    return 0;
}
*/