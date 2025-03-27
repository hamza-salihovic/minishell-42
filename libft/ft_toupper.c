/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_toupper.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/08 12:13:35 by hasaliho          #+#    #+#             */
/*   Updated: 2024/09/20 19:53:16 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_toupper(int c)
{
	unsigned char	cu;

	cu = (unsigned char) c;
	if (cu <= 'z' && cu >= 'a')
		return (cu - ('a' - 'A'));
	return (c);
}

/*
#include <stdio.h>
#include <ctype.h>  // For the standard toupper function
#include "libft.h"  // Assuming your custom ft_toupper is declared here

// Test function to compare results of standard toupper and your ft_toupper
void run_test(int c)
{
    int std_result = toupper(c);       // Standard library function
    int custom_result = ft_toupper(c); // Your custom function

    // Display the test result
    printf("Input: %d ('%c') | Standard toupper: %d ('%c') 
	| Custom ft_toupper: %d ('%c')\n",
           c, (c >= 32 && c <= 126) ? c : '?',   
		   // Check if input is a printable character
           std_result, (std_result >= 32 && std_result <= 126) ? 
		   std_result : '?',
           custom_result, (custom_result >= 32 && 
		   custom_result <= 126) ? custom_result : '?');

    // Check if the results match
    if (std_result != custom_result) {
        printf("Mismatch detected!\n");
    }
}

int main(void)
{
    // Test cases
    run_test('a');      // Lowercase letter
    run_test('z');      // Lowercase letter
    run_test('A');      // Uppercase letter
    run_test('Z');      // Uppercase letter
    run_test('0');      // Digit
    run_test('9');      // Digit
    run_test('@');      // Symbol
    run_test(' ');      // Space
    run_test('\0');     // Null terminator
    run_test(EOF);      // End of File

    // Test with extended ASCII characters (only meaningful if the 
	platform supports extended ASCII)
    run_test(128);      // Extended ASCII
    run_test(255);      // Extended ASCII

    return 0;
}
*/