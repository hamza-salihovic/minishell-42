/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/02 16:20:30 by hasaliho          #+#    #+#             */
/*   Updated: 2024/09/20 19:50:45 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char		*sub;
	size_t		i;
	size_t		s_count;

	if (!s)
		return (NULL);
	s_count = ft_strlen(s);
	if ((s_count - start) < len)
		len = s_count - start;
	if (len == 0 || start >= s_count)
		return (ft_calloc(1, sizeof(char)));
	i = 0;
	sub = (char *)malloc((len * sizeof(char)) + 1);
	if (!sub)
		return (NULL);
	while (i < len)
	{
		sub[i] = s[start];
		start++;
		i++;
	}
	sub[i] = '\0';
	return (sub);
}

/*
#include <stdio.h>
#include <stdlib.h>  // For malloc/free
#include <string.h>  // For standard strlen

// Prototype of your ft_substr function
char *ft_substr(char const *s, unsigned int start, size_t len);

int main(void)
{
    char *str;
    char *substr;

    // Test 1: Normal case, extract from middle
    str = "Hello, World!";
    substr = ft_substr(str, 7, 5);  // Should extract "World"
    if (substr)
    {
        printf("Test 1: Extracted substring: %s\n", substr);
        free(substr);
    }
    else
    {
        printf("Test 1: ft_substr returned NULL\n");
    }

    // Test 2: Start index greater than string length 
	(should return an empty string)
    substr = ft_substr(str, 20, 5);  // Out of bounds
    if (substr)
    {
        printf("Test 2: Extracted substring: '%s' 
		(expected empty string)\n", substr);
        free(substr);
    }
    else
    {
        printf("Test 2: ft_substr returned NULL\n");
    }

    // Test 3: Extract full string
    substr = ft_substr(str, 0, strlen(str));  // Should extract the full string
    if (substr)
    {
        printf("Test 3: Extracted substring: %s\n", substr);
        free(substr);
    }
    else
    {
        printf("Test 3: ft_substr returned NULL\n");
    }

    // Test 4: Length exceeds the string size
    substr = ft_substr(str, 7, 50);  
	// Should extract "World!" and stop at the end
    if (substr)
    {
        printf("Test 4: Extracted substring: %s\n", substr);
        free(substr);
    }
    else
    {
        printf("Test 4: ft_substr returned NULL\n");
    }

    // Test 5: Empty string input
    str = "";
    substr = ft_substr(str, 0, 5);  // Should return an empty string
    if (substr)
    {
        printf("Test 5: Extracted substring: '%s' 
		(expected empty string)\n", substr);
        free(substr);
    }
    else
    {
        printf("Test 5: ft_substr returned NULL\n");
    }

    // Test 6: NULL string input
    substr = ft_substr(NULL, 0, 5);  // Should return NULL
    if (substr == NULL)
    {
        printf("Test 6: ft_substr correctly returned NULL for NULL input\n");
    }
    else
    {
        printf("Test 6: ft_substr did not return NULL for NULL input\n");
        free(substr);
    }

    return 0;
}
*/