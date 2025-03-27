/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/08 16:49:01 by hasaliho          #+#    #+#             */
/*   Updated: 2024/09/14 12:29:00 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	char	ch;
	char	*end;
	size_t	size;

	size = 0;
	while (s[size])
		size++;
	end = (char *)(s + size);
	ch = (char)c;
	while (end >= s)
	{
		if (*end == ch)
			return (end);
		end--;
	}
	return (NULL);
}

/*
#include "libft.h"
#include <stdio.h>
#include <string.h>  // For the standard strrchr

void test_strrchr(const char *s, int c)
{
    char *std_result = strrchr(s, c);
    char *custom_result = ft_strrchr(s, c);

    printf("String: \"%s\", Char: '%c'\n", s, c);
    printf("Standard strrchr: %p, Custom ft_strrchr: %p\n", 
	std_result, custom_result);

    if (std_result != custom_result)
    {
        printf("Mismatch detected!\n");
    }
    else
    {
        printf("Both functions return: %s\n", 
		custom_result ? custom_result : "(null)");
    }
    printf("--------------------------------------------------\n");
}

int main(void)
{
    // Test cases
    test_strrchr("Hello, World!", 'o');  // Should return the last 'o'
    test_strrchr("Hello, World!", 'H');  // Should return 'H' (first character)
    test_strrchr("Hello, World!", '\0'); // Should return the null terminator
    test_strrchr("Hello, World!", 'z');  // Character not found, 
	should return NULL

    return 0;
}
*/