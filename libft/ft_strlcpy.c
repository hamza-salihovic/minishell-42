/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/05 13:35:56 by hasaliho          #+#    #+#             */
/*   Updated: 2024/09/22 10:49:44 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize)
{
	size_t	i;
	size_t	s_len;

	i = 0;
	s_len = 0;
	while (src[s_len])
	{
		s_len++;
	}
	if (dstsize > 0)
	{
		while (i < dstsize -1 && src[i])
		{
			dst[i] = src[i];
			i++;
		}
		dst[i] = '\0';
	}
	return (s_len);
}

/*
#include <stdio.h>
#include <string.h>
// Main function with tests comparing ft_strlcpy and strlcpy
int main(void)
{
    char dest1[20];
    char dest2[20];
    size_t ret1, ret2;

    // Test case 1: Basic usage, normal copy
    ret1 = ft_strlcpy(dest1, "Hello, World!", sizeof(dest1));
    ret2 = strlcpy(dest2, "Hello, World!", sizeof(dest2));
    printf("Test 1 - ft_strlcpy: '%s', strlcpy: '%s', 
	Returned: %zu vs %zu\n", dest1, dest2, ret1, ret2);

    // Test case 2: dstsize smaller than source length
    ret1 = ft_strlcpy(dest1, "Hello, World!", 6);
    ret2 = strlcpy(dest2, "Hello, World!", 6);
    printf("Test 2 - ft_strlcpy: '%s', strlcpy: '%s', 
	Returned: %zu vs %zu\n", dest1, dest2, ret1, ret2);

    // Test case 3: dstsize is exactly the 
	length of the source + 1 (for null terminator)
    ret1 = ft_strlcpy(dest1, "Hello", 6);
    ret2 = strlcpy(dest2, "Hello", 6);
    printf("Test 3 - ft_strlcpy: '%s', strlcpy: '%s', 
	Returned: %zu vs %zu\n", dest1, dest2, ret1, ret2);

    // Test case 4: dstsize is 0
    ret1 = ft_strlcpy(dest1, "Hello, World!", 0);
    ret2 = strlcpy(dest2, "Hello, World!", 0);
    printf("Test 4 - ft_strlcpy: '%s', strlcpy: '%s', 
	Returned: %zu vs %zu (Dosent copy anything but it will print 
	Hello from the last test case because it is still in memory)\n", 
	dest1, dest2, ret1, ret2);

    // Test case 5: src is empty
    ret1 = ft_strlcpy(dest1, "", sizeof(dest1));
    ret2 = strlcpy(dest2, "", sizeof(dest2));
    printf("Test 5 - ft_strlcpy: '%s', strlcpy: '%s', 
	Returned: %zu vs %zu\n", dest1, dest2, ret1, ret2);

    // Test case 6: dstsize is larger than the source string
    ret1 = ft_strlcpy(dest1, "Hello", 20);
    ret2 = strlcpy(dest2, "Hello", 20);
    printf("Test 6 - ft_strlcpy: '%s', strlcpy: '%s', 
	Returned: %zu vs %zu\n", dest1, dest2, ret1, ret2);

    return 0;
}
*/