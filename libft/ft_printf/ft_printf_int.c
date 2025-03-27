/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_int.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/03 16:06:24 by hasaliho          #+#    #+#             */
/*   Updated: 2024/12/19 18:27:12 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"
#include "ft_printf.h"

int	ft_printf_int(int d, int width, bool zero_padding)
{
	char	*str;
	int		counter;

	str = ft_itoa(d);
	counter = ft_printf_string(str, width, zero_padding);
	free(str);
	return (counter);
}
