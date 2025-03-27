/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/01 14:45:29 by hasaliho          #+#    #+#             */
/*   Updated: 2024/12/19 18:28:50 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <stdbool.h>
# include "../libft.h"

int		ft_printf(const char *format, ...);

int		ft_printf_format_helper(char c, va_list *args, int width,
			bool zero_padding);
int		ft_printf_char(int c, int width, bool zero_padding);
int		ft_printf_string(const char *s, int width, bool zero_padding);
int		ft_printf_pointer_hex(void *ptr, int width, bool zero_padding);
int		ft_printf_int(int d, int width, bool zero_padding);
int		ft_printf_unsigned_int(unsigned int u, int width, bool zero_padding);
int		ft_printf_hex(unsigned long x, char format, int width,
			bool zero_padding);
char	*ft_itoa_base(unsigned long num, int base);
int		ft_printf_width(int width, bool zero_padding);

#endif