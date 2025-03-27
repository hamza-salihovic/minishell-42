/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_unsigned_int.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/03 16:40:47 by hasaliho          #+#    #+#             */
/*   Updated: 2024/12/19 17:50:38 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf_unsigned_int(unsigned int u, int width, bool zero_padding)
{
	char	*str;
	int		counter;

	str = ft_itoa_base(u, 10);
	counter = ft_printf_string(str, width, zero_padding);
	free(str);
	return (counter);
}
