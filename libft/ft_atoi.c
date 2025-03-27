/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/10 14:55:29 by hasaliho          #+#    #+#             */
/*   Updated: 2024/09/20 19:24:35 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_atoi(const char *str)
{
	bool		is_minus;
	long long	result;

	result = 0;
	is_minus = false;
	while (*str == '\t' || *str == '\n' || *str == '\v'
		|| *str == '\f' || *str == '\r' || *str == ' ')
		str++;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			is_minus = true;
		str++;
	}
	while (ft_isdigit(*str))
		result = result * 10 + (*str++ - '0');
	if (is_minus)
		result = -result;
	if (result < INT_MIN)
		return (INT_MIN);
	if (result > INT_MAX)
		return (INT_MAX);
	return ((int)result);
}

/*
#include <stdio.h>

int main(void)
{
    // Test cases for overflow and underflow
    printf("%d\n", ft_atoi("2147483647"));        
	// Expected: 2147483647 (INT_MAX)
    printf("%d\n", ft_atoi("-2147483648"));       
	// Expected: -2147483648 (INT_MIN)
    printf("%d\n", ft_atoi("2147483648"));        
	// Expected: 2147483647 (Overflow -> INT_MAX)
    printf("%d\n", ft_atoi("-2147483649"));       
	// Expected: -2147483648 (Underflow -> INT_MIN)
    printf("%d\n", ft_atoi("9999999999999999"));  
	// Expected: 2147483647 (Overflow -> INT_MAX)
    printf("%d\n", ft_atoi("-9999999999999999")); 
	// Expected: -2147483648 (Underflow -> INT_MIN)
    
    return 0;
}
*/