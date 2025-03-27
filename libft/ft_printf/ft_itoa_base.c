/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa_base.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/03 16:58:46 by hasaliho          #+#    #+#             */
/*   Updated: 2024/12/19 17:48:58 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"
#include "ft_printf.h"

static size_t	size_malloc(unsigned long num, int base)
{
	size_t	size;

	size = 1;
	while (num >= (unsigned long)base)
	{
		num /= base;
		size++;
	}
	return (size);
}

char	*ft_itoa_base(unsigned long num, int base)
{
	const char	*hex;
	char		*str;
	size_t		len;

	if (base < 2 || base > 16)
		return (NULL);
	hex = "0123456789abcdef";
	len = size_malloc(num, base);
	str = malloc(len + 1);
	if (!str)
		return (NULL);
	str[len] = '\0';
	while (len--)
	{
		str[len] = hex[num % base];
		num /= base;
	}
	return (str);
}
