/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/14 12:31:56 by hasaliho          #+#    #+#             */
/*   Updated: 2024/09/22 10:49:22 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strdup(const char *s1)
{
	char	*s;
	size_t	count;
	size_t	i;

	i = 0;
	count = ft_strlen(s1);
	s = ft_calloc(count + 1, sizeof(char));
	if (s)
	{
		while (count > i)
		{
			s[i] = s1[i];
			i++;
		}
	}
	return (s);
}

/*
#include <stdio.h>
#include <string.h>  // For comparison with standard strdup
#include <stdlib.h>  // For free

// Prototype of your ft_strdup function
char *ft_strdup(const char *s1);

int main(void)
{
    // Test 1: Normal string duplication
    char *str1 = "Hello, World!";
    char *dup1 = ft_strdup(str1);
    if (dup1)
    {
        printf("Test 1: Duplicated string: %s\n", dup1);
        free(dup1);  // Don't forget to free the allocated memory
    }
    else
    {
        printf("Test 1: ft_strdup returned NULL\n");
    }

    // Test 2: Empty string duplication
    char *str2 = "";
    char *dup2 = ft_strdup(str2);
    if (dup2)
    {
        printf("Test 2: Duplicated empty string: %s\n", dup2);
        free(dup2);
    }
    else
    {
        printf("Test 2: ft_strdup returned NULL\n");
    }

    // Test 3: Long string duplication
    char *str3 = "This is a much longer string 
	that we're testing for duplication!";
    char *dup3 = ft_strdup(str3);
    if (dup3)
    {
        printf("Test 3: Duplicated long string: %s\n", dup3);
        free(dup3);
    }
    else
    {
        printf("Test 3: ft_strdup returned NULL\n");
    }

    // Test 4: Compare ft_strdup with standard strdup
    char *std_dup = strdup(str1);
    char *ft_dup = ft_strdup(str1);
    if (ft_dup && std_dup && strcmp(ft_dup, std_dup) == 0)
    {
        printf("Test 4: ft_strdup and standard 
		strdup produce identical results\n");
    }
    else
    {
        printf("Test 4: Mismatch between ft_strdup and standard strdup\n");
    }
    free(ft_dup);
    free(std_dup);

    // Test 5: Check behavior with NULL input (if you want to handle it)
    char *dup5 = ft_strdup(NULL);
    if (dup5 == NULL)
    {
        printf("Test 5: ft_strdup correctly returned NULL for NULL input\n");
    }
    else
    {
        printf("Test 5: ft_strdup did not return NULL for NULL input\n");
        free(dup5);
    }

    return 0;
}
*/