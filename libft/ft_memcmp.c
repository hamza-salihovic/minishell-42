/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/10 12:11:30 by hasaliho          #+#    #+#             */
/*   Updated: 2024/09/22 10:48:00 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	size_t			i;
	unsigned char	*str1;
	unsigned char	*str2;

	str1 = (unsigned char *)s1;
	str2 = (unsigned char *)s2;
	i = 0;
	if (n == 0)
		return (0);
	while (i < n)
	{
		if (str1[i] != str2[i])
			return (str1[i] - str2[i]);
		i++;
	}
	return (0);
}

/*
#include <stdio.h>

int main(void)
{
    // Test 1: Same memory blocks, Expected: Equal
    char str1[] = "abcdef";
    char str2[] = "abcdef";
    int result = ft_memcmp(str1, str2, 6);
    printf("Test 1 - Comparing identical strings: ");
    if (result == 0)
        printf("Equal\n");
    else
        printf("Different. Result: %d\n", result);

    // Test 2: Different memory blocks (last character differs), 
	Expected: negative
    char str3[] = "abcdef";
    char str4[] = "abcdeg";
    result = ft_memcmp(str3, str4, 6);
    printf("Test 2 - Comparing strings with one different character: ");
    if (result == 0)
        printf("Equal\n");
    else
        printf("Different. Result: %d\n", result);

    // Test 3: Compare only part of the memory (first characters equal), 
	Expected: Equal
    result = ft_memcmp(str3, str4, 5);
    printf("Test 3 - Comparing first 5 characters (same): ");
    if (result == 0)
        printf("Equal\n");
    else
        printf("Different. Result: %d\n", result);

    // Test 4: Comparing memory with null bytes, Expected: Negative
    char str5[] = "abc\0def";
    char str6[] = "abc\0xyz";
    result = ft_memcmp(str5, str6, 7);
    printf("Test 4 - Comparing strings with null bytes: ");
    if (result == 0)
        printf("Equal\n");
    else
        printf("Different. Result: %d\n", result);

    // Test 5: Compare no bytes (n == 0), Expected: Equal
    result = ft_memcmp(str5, str6, 0);
    printf("Test 5 - Comparing with n = 0: ");
    if (result == 0)
        printf("Equal (n = 0)\n");
    else
        printf("Different. Result: %d\n", result);

    // Test 6: Different memory blocks (first character differs), 
	Expected: Positive
    char str7[] = "zbcdef";
    char str8[] = "abcdef";
    result = ft_memcmp(str7, str8, 6);
    printf("Test 6 - Comparing strings with first character different: ");
    if (result == 0)
        printf("Equal\n");
    else
        printf("Different. Result: %d\n", result);

    return 0;
}
*/