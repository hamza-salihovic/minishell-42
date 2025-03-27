/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/01 14:47:14 by hasaliho          #+#    #+#             */
/*   Updated: 2024/12/19 18:28:12 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static bool	width_helper(const char **format, int *width);

int	ft_printf(const char *format, ...)
{
	va_list			args;
	unsigned int	counter;
	int				width;
	bool			zero_padding;

	counter = 0;
	if (!format)
		return (-1);
	va_start(args, format);
	while (*format)
	{
		if (*format == '%')
		{
			format++;
			zero_padding = width_helper(&format, &width);
			if (*format)
				counter += ft_printf_format_helper(*format, &args, width,
						zero_padding);
		}
		else
			counter += ft_printf_char(*format, 0, false);
		format++;
	}
	va_end(args);
	return (counter);
}

static bool	width_helper(const char **format, int *width)
{
	bool	is_zero;

	is_zero = false;
	if (**format == '0')
		is_zero = true;
	*width = 0;
	while (**format >= '0' && **format <= '9')
	{
		*width = (*width) * 10 + (**format - '0');
		(*format)++;
	}
	return (is_zero);
}
