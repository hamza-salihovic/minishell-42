/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_width.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/11 13:31:43 by hasaliho          #+#    #+#             */
/*   Updated: 2024/12/19 18:10:52 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf_width(int width, bool zero_padding)
{
	char	padding;
	int		counter;

	counter = 0;
	padding = ' ';
	if (zero_padding)
		padding = '0';
	while (width > 0)
	{
		counter += ft_printf_char(padding, 0, false);
		width--;
	}
	return (counter);
}
