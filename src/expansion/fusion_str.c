/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fusion_str.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/29 08:09:24 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/29 09:08:19 by hasaliho         ###   ########.fr       */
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

static char	*fusion_str(char *src, char *placeholder, char *value)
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

/**
 * @brief Performs variable substitution and handles cleanup coordination
 * @details Orchestrates the fusion_str call and manages memory cleanup
 *          for the expansion pipeline with proper error handling.
 *
 * @param str Original string containing placeholder (ownership transferred)
 * @param placeholder Variable placeholder to replace (ownership transferred)
 * @param expanded_value Replacement value (ownership transferred)
 * @return Newly allocated string with substitution performed
 *
 * @note All input parameters are freed automatically by this function
 * @note Uses fusion_str() for actual string replacement
 * @note Handles cleanup through cleanup_string_expansion()
 * @see update_expanded_str() for coordination context
 *
 * @code
 * char *result = perform_fusion(str, placeholder, value);
 * // str, placeholder, and value are freed automatically
 * @endcode
 */
char	*perform_fusion(char *str, char *placeholder,
								char *expanded_value)
{
	char	*fusion;

	if (!str || !placeholder || !expanded_value)
	{
		if (str)
			free(str);
		if (placeholder)
			free(placeholder);
		if (expanded_value)
			free(expanded_value);
		return (NULL);
	}
	fusion = fusion_str(str, placeholder, expanded_value);
	cleanup_string_expansion(str, placeholder, expanded_value);
	return (fusion);
}
