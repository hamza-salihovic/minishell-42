/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tolower.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/08 12:48:40 by hasaliho          #+#    #+#             */
/*   Updated: 2024/09/20 19:52:33 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_tolower(int c)
{
	unsigned char	cu;

	cu = (unsigned char) c;
	if (cu <= 'Z' && cu >= 'A')
		return (cu + ('a' - 'A'));
	return (c);
}

/*
#include <stdio.h>
#include <ctype.h>  // For the standard tolower function
#include "libft.h"  // Assuming your custom ft_tolower is declared here

// Test function to compare results of standard tolower and your ft_tolower
void run_tolower_test(int c)
{
    int std_result = tolower(c);       // Standard library function
    int custom_result = ft_tolower(c); // Your custom function

    // Display the test result
    printf("Input: %d ('%c') | Standard tolower: %d ('%c') 
	| Custom ft_tolower: %d ('%c')\n",
           c, (c >= 32 && c <= 126) ? c : '?',  
		    // Check if input is a printable character
           std_result, (std_result >= 32 && std_result <= 126) ? 
		   std_result : '?',
           custom_result, (custom_result >= 32 && custom_result 
		   <= 126) ? custom_result : '?');

    // Check if the results match
    if (std_result != custom_result) {
        printf("Mismatch detected for input: %d ('%c')\n", c, 
		(c >= 32 && c <= 126) ? c : '?');
    }
}

int main(void)
{
    // Uppercase to lowercase conversions
    run_tolower_test('A');      // Uppercase letter
    run_tolower_test('Z');      // Uppercase letter
    run_tolower_test('M');      // Uppercase letter

    // Lowercase letters (no conversion expected)
    run_tolower_test('a');      // Lowercase letter
    run_tolower_test('z');      // Lowercase letter
    run_tolower_test('m');      // Lowercase letter

    // Digits (no conversion expected)
    run_tolower_test('0');      // Digit
    run_tolower_test('9');      // Digit

    // Special characters and symbols (no conversion expected)
    run_tolower_test('@');      // Symbol
    run_tolower_test('!');      // Symbol
    run_tolower_test(' ');      // Space

    // Edge cases
    run_tolower_test('\0');     // Null terminator
    run_tolower_test(EOF);      // End of File (-1)

    // Extended ASCII characters (only meaningful if the 
	platform supports extended ASCII)
    run_tolower_test(128);      // Extended ASCII
    run_tolower_test(255);      // Extended ASCII

    return 0;
}
*/