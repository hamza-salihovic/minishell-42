/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/10 14:20:24 by hasaliho          #+#    #+#             */
/*   Updated: 2024/09/11 17:46:10 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *haystack, const char *needle, size_t len)
{
	size_t	i;
	size_t	j;

	i = 0;
	if (!needle[0])
		return ((char *)haystack);
	while (len > i && haystack[i])
	{
		j = 0;
		while (haystack[i + j] == needle[j] && haystack[i + j] && len > (i + j))
			j++;
		if (!needle[j])
			return ((char *)haystack + i);
		i++;
	}
	return (NULL);
}

/*
#include <stdio.h>
#include <string.h>  // for comparison with the actual strnstr function

int main(void)
{
    const char *haystack = "Hello World!";
    const char *needle1 = "World";
    const char *needle2 = "Hello";
    const char *needle3 = "!";
    const char *needle4 = "";
    const char *needle5 = "NotFound";
    size_t len1 = 12;  // length of the haystack
    size_t len2 = 5;   // cut off part of haystack

    // Test Case 1: Normal case, needle found within len
    printf("Test 1: %s\n", ft_strnstr(haystack, 
	needle1, len1)); // Expected: World!
    
    // Test Case 2: Needle at the beginning
    printf("Test 2: %s\n", ft_strnstr(haystack, 
	needle2, len1)); // Expected: Hello World!
    
    // Test Case 3: Needle is a single character at the end
    printf("Test 3: %s\n", ft_strnstr(haystack, needle3, len1)); // Expected: !
    
    // Test Case 4: Needle is an empty string (should return haystack)
    printf("Test 4: %s\n", ft_strnstr(haystack, 
	needle4, len1)); // Expected: Hello World!
    
    // Test Case 5: Needle not found in haystack
    printf("Test 5: %s\n", ft_strnstr(haystack, 
	needle5, len1)); // Expected: (null)
    
    // Test Case 6: Len < hay, needle not fully within range
    printf("Test 6: %s\n", ft_strnstr(haystack, 
	needle1, len2)); // Expected: (null)
    
    // Test Case 7: Empty needle with restricted length
    printf("Test 7: %s\n", ft_strnstr(haystack, 
	needle4, len2)); // Expected: Hello World!

    return 0;
}
*/