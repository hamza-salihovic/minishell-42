/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/04 13:19:18 by hasaliho          #+#    #+#             */
/*   Updated: 2024/09/22 16:14:05 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dst, const void *src, size_t len)
{
	size_t				i;
	unsigned char		*dest;
	const unsigned char	*source;

	dest = (unsigned char *)dst;
	source = (const unsigned char *)src;
	if (dest == source || len == 0)
		return (dst);
	if (source < dest && dest < source + len)
	{
		i = len;
		while (i-- > 0)
			dest[i] = source[i];
	}
	else
	{
		i = 0;
		while (i < len)
		{
			dest[i] = source[i];
			i++;
		}
	}
	return (dst);
}
/*
#include <stdio.h>
#include <string.h>
#include "libft.h"  // Include your ft_memmove function here

int main(void) {
    // Test 1: Complex overlapping with boundary condition
    char buffer1[100] = "This is a complex overlapping test for memmove.";
    printf("Test 1: Before memmove: %s\n", buffer1);
    ft_memmove(buffer1 + 10, buffer1, 30);  // Overlapping region
    printf("Test 1: After memmove: %s\n", buffer1);

    // Test 2: Small overlapping region at the end of the buffer
    char buffer2[50] = "1234567890";
    printf("\nTest 2: Before memmove: %s\n", buffer2);
    ft_memmove(buffer2 + 2, buffer2, 8);  // Moving part of the string
    printf("Test 2: After memmove: %s\n", buffer2);

    // Test 3: Copying overlapping memory, backward copying required
    char buffer3[50] = "abcdefghijklmnopqrstuvwxyz";
    printf("\nTest 3: Before memmove: %s\n", buffer3);
    ft_memmove(buffer3 + 5, buffer3, 20);  // Overlapping with backward copy
    printf("Test 3: After memmove: %s\n", buffer3);

    // Test 4: Copying to the same memory region (no-op)
    char buffer4[50] = "Hello World";
    printf("\nTest 4: Before memmove: %s\n", buffer4);
    ft_memmove(buffer4, buffer4, 5);  // No-op, should remain the same
    printf("Test 4: After memmove: %s\n", buffer4);

    // Test 5: Zero-length copy (len = 0)
    char buffer5[50] = "No changes should happen";
    printf("\nTest 5: Before memmove: %s\n", buffer5);
    ft_memmove(buffer5, buffer5 + 5, 0);  // len == 0, no changes should occur
    printf("Test 5: After memmove: %s\n", buffer5);

    // Test 6: Overlapping memory with a large move
    char buffer6[50] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    printf("\nTest 6: Before memmove: %s\n", buffer6);
    ft_memmove(buffer6 + 5, buffer6, 20);  // Larger overlap
    printf("Test 6: After memmove: %s\n", buffer6);

    // Test 7: Testing memory regions near boundary conditions
    char *buffer7 = malloc(50);
    strcpy(buffer7, "This is a boundary condition test.");
    printf("\nTest 7: Before memmove: %s\n", buffer7);
    ft_memmove(buffer7 + 20, buffer7, 10);  // Moving part of the string
    printf("Test 7: After memmove: %s\n", buffer7);
    free(buffer7);

    // Extra tests comparing memmove vs ft_memmove
    char str1[50] = "Hello, World!";
    char str1_copy[50] = "Hello, World!";
    
    memmove(str1 + 13, str1, 13);
    ft_memmove(str1_copy + 13, str1_copy, 13);
    printf("\nTest 8 - Non-overlapping:\nOriginal: %s\nCustom:
	   %s\n\n", str1 + 13, str1_copy + 13);

    char str2[50] = "Hello, World!";
    char str2_copy[50] = "Hello, World!";
    
    memmove(str2 + 6, str2, 13);
    ft_memmove(str2_copy + 6, str2_copy, 13);
    printf("Test 9 - Overlapping (src < dest):\nOriginal: %s\nCustom:
	   %s\n\n", str2, str2_copy);

    return 0;
}
*/