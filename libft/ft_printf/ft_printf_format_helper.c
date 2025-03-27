/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_format_helper.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/03 15:08:29 by hasaliho          #+#    #+#             */
/*   Updated: 2024/12/19 18:25:39 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"
#include "ft_printf.h"

static int	invalid_print(char c, int width, bool zero_padding);

int	ft_printf_format_helper(char c, va_list *args, int width, bool zero_padding)
{
	if (c == 'c')
		return (ft_printf_char(va_arg(*args, int), width, zero_padding));
	else if (c == 's')
		return (ft_printf_string(va_arg(*args, char *), width, zero_padding));
	else if (c == 'd' || c == 'i')
		return (ft_printf_int(va_arg(*args, int), width, zero_padding));
	else if (c == 'u')
		return (ft_printf_unsigned_int(va_arg(*args, unsigned int), width,
				zero_padding));
	else if (c == 'p')
		return (ft_printf_pointer_hex(va_arg(*args, void *), width,
				zero_padding));
	else if (c == 'x' || c == 'X')
		return (ft_printf_hex(va_arg(*args, unsigned int), c, width,
				zero_padding));
	else if (c == '%')
		return (ft_printf_char('%', 0, false));
	else
		return (invalid_print(c, width, zero_padding));
}

static int	invalid_print(char c, int width, bool zero_padding)
{
	int	count;

	count = 0;
	count += ft_printf_char('%', 0, false);
	if (zero_padding)
		count += ft_printf_char('0', 0, false);
	if (width > 0)
		count += ft_printf_int(width, 0, 0);
	if (!ft_isalpha(c))
		count += ft_printf_char(c, 0, false);
	return (count);
}
