/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fusion_str.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/29 08:09:24 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/22 16:34:48 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

/**
 * @brief Validates fusion parameters and handles edge cases
 * @param src Source string to process
 * @param placeholder Variable placeholder to replace  
 * @param value Replacement value string
 * @return Newly allocated result string or 
 * NULL if normal processing should continue
 */
static char	*validate_fusion(char *src, char *placeholder, char *value)
{
	if (!src)
		return (NULL);
	if (!value || src[0] == '\0')
		return (track(ft_strdup("")));
	if (!placeholder || placeholder[0] == '\0')
		return (track(ft_strdup(src)));
	if (ft_strncmp(src, placeholder, ft_strlen(placeholder)) == 0
		&& ft_strlen(src) == ft_strlen(placeholder))
		return (track(ft_strdup(value)));
	return (NULL);
}

/**
 * @brief Checks if source string conditions require special handling
 * @param src Source string to analyze
 * @param place_h Placeholder variable name
 * @param value Replacement value
 * @return true if special handling needed, false for normal processing
 */
static bool	is_source_equal_to_placeholder(char *src, char *place_h,
			char *value)
{
	return (!src || !value || src[0] == '\0' || !place_h || place_h[0] == '\0'
		|| (ft_strncmp(src, place_h, ft_strlen(place_h)) == 0
			&& ft_strlen(src) == ft_strlen(place_h)));
}

/**
 * @brief Performs the actual character-by-character string fusion operation
 * @param data Fusion operation data structure containing source, destination,
 *             placeholder position, and replacement value
 * @return void
 */
static void	fusion_creator(t_fusion_data *data)
{
	char	*value_to_use;

	value_to_use = data->value;
	while (data->src && *data->src)
	{
		if (*data->src == '$' && data->src < data->begin)
		{
			data->src++;
		}
		else if (data->src == data->begin)
		{
			data->src += ft_strlen(data->placeholder);
			if (value_to_use && *value_to_use)
			{
				ft_memcpy(data->fusion, value_to_use, ft_strlen(value_to_use));
				data->fusion += ft_strlen(value_to_use);
			}
		}
		else
		{
			*data->fusion++ = *data->src++;
		}
	}
	*data->fusion = '\0';
}

/**
 * @brief Coordinates string fusion operation with memory management
 * @param src Source string containing placeholder
 * @param placeholder Variable name to locate and replace
 * @param value Replacement string value
 * @return Newly allocated string with placeholder replaced by value
 */
static char	*fusion_str(char *src, char *placeholder, char *value)
{
	char			*fusion;
	char			*fusion_begin;
	size_t			size_malloc;
	t_fusion_data	data;
	char			*validated;

	if (is_source_equal_to_placeholder(src, placeholder, value))
	{
		validated = validate_fusion(src, placeholder, value);
		return (validated);
	}
	data.begin = src;
	if (!data.begin)
		return (NULL);
	go_to_valid_dollar_pos(&data.begin);
	size_malloc = ((ft_strlen(src)) - (ft_strlen(placeholder))
			+ (ft_strlen(value)));
	fusion = track(ft_calloc(1, size_malloc + 1));
	fusion_begin = fusion;
	data.fusion = fusion;
	data.src = src;
	data.placeholder = placeholder;
	data.value = value;
	fusion_creator(&data);
	return (fusion_begin);
}

/**
 * @brief Performs variable substitution and handles cleanup coordination
 * @param str Original string containing placeholder (ownership transferred)
 * @param placeholder Variable placeholder to replace (ownership transferred)
 * @param expanded_value Replacement value (ownership transferred)
 * @return Newly allocated string with substitution performed
 *
 * @note All input parameters are freed automatically by this function
 */
char	*perform_fusion(char *str, char *placeholder, char *expanded_value)
{
	char	*fusion;

	if (!str || !placeholder || !expanded_value)
	{
		if (str)
			w_free(str);
		if (placeholder)
			w_free(placeholder);
		if (expanded_value)
			w_free(expanded_value);
		return (NULL);
	}
	fusion = fusion_str(str, placeholder, expanded_value);
	cleanup_string_expansion(str, placeholder, expanded_value);
	return (fusion);
}
