/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_hex.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/04 18:26:52 by hasaliho          #+#    #+#             */
/*   Updated: 2024/12/19 18:10:23 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"
#include "ft_printf.h"

int	ft_printf_hex(unsigned long x, char format, int width, bool zero_padding)
{
	char	*str;
	int		counter;
	size_t	i;

	str = ft_itoa_base(x, 16);
	if (!str)
		return (0);
	if (format == 'X')
	{
		i = 0;
		while (str[i])
		{
			str[i] = ft_toupper(str[i]);
			i++;
		}
	}
	counter = ft_printf_string(str, width, zero_padding);
	free(str);
	return (counter);
}
