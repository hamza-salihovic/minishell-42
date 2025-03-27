/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_string.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/03 14:13:02 by hasaliho          #+#    #+#             */
/*   Updated: 2024/12/19 18:27:34 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"
#include "ft_printf.h"

int	ft_printf_string(const char *s, int width, bool zero_padding)
{
	char	*str;
	int		counter;

	str = (char *)s;
	if (!str)
		str = "(null)";
	counter = ft_strlen(str);
	if (*str == '-' && zero_padding)
	{
		ft_putchar_fd('-', 1);
		str++;
	}
	counter = counter + ft_printf_width(width - counter, zero_padding);
	ft_putstr_fd(str, 1);
	return (counter);
}
