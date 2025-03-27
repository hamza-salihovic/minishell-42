/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/10 11:01:37 by hasaliho          #+#    #+#             */
/*   Updated: 2024/09/22 10:50:00 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	if (n == 0)
		return (0);
	while (s1[i] && i < n && s1[i] == s2[i] && s2[i])
	{
		i++;
	}
	if (n == i)
		return (0);
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

/*
#include <stdio.h>
#include "libft.h"

int main(void)
{
    printf("%d\n", ft_strncmp("hello", "hello", 5));  
	// 0 (same strings)
    printf("%d\n", ft_strncmp("hello", "hell", 5));   
	// positive value ('o' > '\0')
    printf("%d\n", ft_strncmp("abcd", "abcf", 4));    
	// negative value ('d' < 'f')
    printf("%d\n", ft_strncmp("abcd", "abcf", 3));    
	// 0 (only checking first 3 chars)
    printf("%d\n", ft_strncmp("abc", "abcd", 4));     
	// negative value ('\0' < 'd')
    printf("%d\n", ft_strncmp("abcd", "abcD", 4));    
	// positive value ('d' > 'D')
	
	printf("%d\n", ft_strncmp("abc", "abcde", 3));   
	// Expected output: 0 (only 'abc' is compared)
    printf("%d\n", ft_strncmp("abc", "abc", 3));     
	// Expected output: 0 (same strings)
    printf("%d\n", ft_strncmp("abcd", "abcf", 3));   
	// Expected output: 0 (first 3 chars are the same)
    printf("%d\n", ft_strncmp("abcd", "abcf", 4));   
	// Expected output: negative value ('d' < 'f')
    return 0;
}
*/