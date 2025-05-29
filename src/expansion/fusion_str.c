/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fusion_str.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/29 08:09:24 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/29 08:38:32 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	*validate_fusion(char *src, char *placeholder, char *value)
{
	if (!src)
		return (NULL);
	if (!value || src[0] == '\0')
		return (ft_strdup(""));
	if (!placeholder || placeholder[0] == '\0')
		return (ft_strdup(src));
	if (ft_strncmp(src, placeholder, ft_strlen(src)) == 0
		&& ft_strlen(placeholder) <= ft_strlen(src))
		return (ft_strdup(value));
	return (NULL);
}

static bool	is_src_same_as_place_h(char *src, char *place_h, char *value)
{
	return (!src || !value || src[0] == '\0' || !place_h || place_h[0] == '\0'
		|| (ft_strncmp(src, place_h, ft_strlen(src)) == 0
			&& ft_strlen(place_h) <= ft_strlen(src)));
}

static void	fusion_creator(t_fusion_data *data)
{
	while (data->src && *data->src)
	{
		if (data->src < data->begin && *data->src == '$')
			data->src++;
		if (data->src == data->begin)
		{
			data->src += ft_strlen(data->placeholder);
			if (*data->value)
				ft_memcpy(data->fusion, data->value, ft_strlen(data->value));
			data->fusion += ft_strlen(data->value);
		}
		if (!*data->src)
			break ;
		*data->fusion++ = *data->src++;
	}
	*data->fusion = '\0';
}

char	*fusion_str(char *src, char *placeholder, char *value)
{
	char			*begin;
	char			*fusion;
	char			*fusion_begin;
	size_t			size_malloc;
	t_fusion_data	data;

	if (is_src_same_as_place_h(src, placeholder, value))
		return (validate_fusion(src, placeholder, value));
	begin = ft_strnstr(src, placeholder, ft_strlen(src));
	if (!begin)
		return (ft_strdup(src));
	size_malloc = ((ft_strlen(src)) - (ft_strlen(placeholder))
			+ (ft_strlen(value)));
	fusion = w_malloc(size_malloc + 1);
	fusion_begin = fusion;
	data.fusion = fusion;
	data.src = src;
	data.begin = begin;
	data.placeholder = placeholder;
	data.value = value;
	fusion_creator(&data);
	return (fusion_begin);
}
