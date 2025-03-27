/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_pointer_hex.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/03 18:22:53 by hasaliho          #+#    #+#             */
/*   Updated: 2024/12/19 18:10:32 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf_pointer_hex(void *ptr, int width, bool zero_padding)
{
	char	*str;
	int		counter;

	if (!ptr)
		return (ft_printf_string("(nil)", width, zero_padding));
	str = ft_itoa_base((unsigned long)ptr, 16);
	if (!str)
		return (0);
	counter = ft_printf_string("0x", 0, false);
	counter += ft_printf_string(str, width, zero_padding);
	free(str);
	return (counter);
}
