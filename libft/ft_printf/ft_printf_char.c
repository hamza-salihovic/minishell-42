/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_char.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/03 14:47:40 by hasaliho          #+#    #+#             */
/*   Updated: 2024/12/19 18:26:15 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"
#include "ft_printf.h"

int	ft_printf_char(int c, int width, bool zero_padding)
{
	int	counter;

	counter = ft_printf_width(width - 1, zero_padding);
	ft_putchar_fd(c, 1);
	counter ++;
	return (counter);
}
