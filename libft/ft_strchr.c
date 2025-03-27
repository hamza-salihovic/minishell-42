/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/08 16:20:48 by hasaliho          #+#    #+#             */
/*   Updated: 2025/03/27 19:01:22 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strchr(const char *s, int c)
{
	char	ch;

	if (!s)
		return (NULL);
	ch = (char)c;
	while (*s)
	{
		if (*s == ch)
			return ((char *)s);
		s++;
	}
	if (ch == '\0')
		return ((char *)s);
	return (NULL);
}

/*
#include <stdio.h>
#include <string.h>

void test_strchr(const char *s, int c)
{
    char *std_result = strchr(s, c);
    char *custom_result = ft_strchr(s, c);

    // Print the input character differently if it's the null terminator
    if (c == '\0')
    {
        printf("String: \"%s\", Char: '\\0'\n", s);
    }
    else
    {
        printf("String: \"%s\", Char: '%c'\n", s, c);
    }

    printf("Standard strchr: %p, Custom ft_strchr: %p\n", std_result,
	 custom_result);
    
    if (std_result != custom_result)
    {
        printf("Mismatch detected!\n");
    }
    else
    {
        printf("Both functions return: %p\n", custom_result);
    }
    printf("--------------------------------------------------\n");
}

int main(void)
{
    // Test cases
    test_strchr("Hello, World!", 'W');
    test_strchr("Hello, World!", 'o');
    test_strchr("Hello, World!", '!');
    test_strchr("Hello, World!", 'z');    // Character not present
    test_strchr("Hello, World!", '\0');   // Test for null terminator

    return 0;
}
*/