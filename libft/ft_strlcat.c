/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/05 16:56:01 by hasaliho          #+#    #+#             */
/*   Updated: 2024/09/20 19:48:07 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t dstsize)
{
	size_t	d_len;
	size_t	s_len;
	size_t	i;

	d_len = 0;
	s_len = 0;
	while (dst[d_len] != '\0' && d_len < dstsize)
		d_len++;
	while (src[s_len])
		s_len++;
	if (d_len >= dstsize || dstsize == 0)
		return (dstsize + s_len);
	i = 0;
	while (src[i] && (d_len + i) < (dstsize - 1))
	{
		dst[i + d_len] = src[i];
		i++;
	}
	if ((d_len + i) < dstsize)
		dst[i + d_len] = '\0';
	return (d_len + s_len);
}

/*
#include <stdio.h>
#include <string.h>
#include "libft.h"  // Assuming your custom ft_strlcat is declared here

// Function to compare strlcat and ft_strlcat
void run_test_case(const char *test_name, char *dst1, char *dst2, 
const char *src, size_t dstsize)
{
    char original_dst1[50], original_dst2[50];

    // Copy the initial dst strings
    strcpy(original_dst1, dst1);
    strcpy(original_dst2, dst2);

    // Call the original strlcat
    size_t result_strlcat = strlcat(original_dst1, src, dstsize);

    // Call your custom ft_strlcat
    size_t result_ft_strlcat = ft_strlcat(original_dst2, src, dstsize);

    // Print results for comparison
    printf("%s:\n", test_name);
    printf("Original strlcat: result = %zu, dst = '%s'\n", 
	result_strlcat, original_dst1);
    printf("Custom ft_strlcat: result = %zu, dst = '%s'\n", 
	result_ft_strlcat, original_dst2);
    printf("--------------------------------------------------\n");
}

int main(void) {
    char dst1[50], dst2[50];

    // Test Case 1: dstsize is Zero
    strcpy(dst1, "Hello");
    strcpy(dst2, "Hello");
    run_test_case("Test Case 1: dstsize is Zero", dst1, dst2, "World", 0);

    // Test Case 2: dstsize smaller than dLen
    strcpy(dst1, "Hello, ");
    strcpy(dst2, "Hello, ");
    run_test_case("Test Case 2: dstsize smaller than dLen", 
	dst1, dst2, "World", 4);

    // Test Case 3: dstsize exactly matches dLen
    strcpy(dst1, "Hello, ");
    strcpy(dst2, "Hello, ");
    run_test_case("Test Case 3: dstsize exactly matches dLen", 
	dst1, dst2, "World", 7);

    // Test Case 4: dstsize too small to add any characters
    strcpy(dst1, "Hello, ");
    strcpy(dst2, "Hello, ");
    run_test_case("Test Case 4: dstsize too small to add any characters", 
	dst1, dst2, "World", 8);

    // Test Case 5: Exact fit for src and dst (dstsize = dLen + sLen + 1)
    strcpy(dst1, "Hello, ");
    strcpy(dst2, "Hello, ");
    run_test_case("Test Case 5: Exact fit", dst1, dst2, "World", 13);

    // Test Case 6: src is an empty string
    strcpy(dst1, "Hello");
    strcpy(dst2, "Hello");
    run_test_case("Test Case 6: src is an empty string", dst1, dst2, "", 10);

    // Test Case 7: dst is an empty string
    strcpy(dst1, "");
    strcpy(dst2, "");
    run_test_case("Test Case 7: dst is an empty string", 
	dst1, dst2, "World", 10);

    // Test Case 8: dstsize is 1
    strcpy(dst1, "Hello");
    strcpy(dst2, "Hello");
    run_test_case("Test Case 8: dstsize is 1", dst1, dst2, "World", 1);

    return 0;
}
*/