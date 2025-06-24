/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_expansion_fusion.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/24 15:47:08 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/24 15:57:04 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

/**
 * @brief Validates and handles special cases for string fusion.
 *
 * Handles edge cases for string fusion operations where either the source,
 * placeholder or value strings are empty or match exactly. Returns appropriate
 * default values without performing full fusion in these cases.
 *
 * @param src The original source string.
 * @param placeholder The variable placeholder to be replaced.
 * @param value The value to replace the placeholder with.
 * @return Allocated string with simple result or NULL if full fusion needed.
 * @note Returned string must be freed by caller.
 */
static char	*validate_fusion_hd(char *src, char *placeholder, char *value)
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
 * @brief Checks if source string exactly matches placeholder.
 *
 * Determines whether the source string consists solely of the placeholder
 * text, indicating a simple replacement case that doesn't require complex
 * string fusion.
 *
 * @param src The source string to check.
 * @param place_h The placeholder string to compare against.
 * @param value The replacement value (unused in comparison).
 * @return true if source equals placeholder exactly, false otherwise.
 */
static bool	is_source_equal_to_placeholder_hd(char *src, char *place_h,
		char *value)
{
	return (!src || !value || src[0] == '\0' || !place_h || place_h[0] == '\0'
		|| (ft_strncmp(src, place_h, ft_strlen(place_h)) == 0
			&& ft_strlen(src) == ft_strlen(place_h)));
}

/**
 * @brief Performs the actual string fusion operation.
 *
 * Constructs the fused string by combining parts of the source string with
 * the replacement value, skipping the placeholder section. Handles both
 * the text before the placeholder and after it, inserting the replacement
 * value in the middle.
 *
 * @param data Pointer to fusion data structure containing all necessary
 *             components for the operation.
 */
static void	fusion_creator_hd(t_fusion_data *data)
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
 * @brief Creates a new string by fusing source with replacement value.
 *
 * Allocates and constructs a new string where the placeholder in the source
 * string is replaced with the provided value. Handles edge cases through
 * validate_fusion_hd() and performs the actual fusion through
 * fusion_creator_hd().
 *
 * @param src The source string containing the placeholder.
 * @param placeholder The text to be replaced in the source string.
 * @param value The replacement text for the placeholder.
 * @return Newly allocated fused string, or NULL on error.
 * @note Returned string must be freed by caller.
 */
static char	*fusion_str_hd(char *src, char *placeholder, char *value)
{
	char			*fusion;
	char			*fusion_begin;
	size_t			size_malloc;
	t_fusion_data	data;
	char			*validated;

	if (is_source_equal_to_placeholder_hd(src, placeholder, value))
	{
		validated = validate_fusion_hd(src, placeholder, value);
		return (validated);
	}
	data.begin = src;
	if (!data.begin)
		return (NULL);
	go_to_valid_dollar_pos_hd(&data.begin);
	size_malloc = ((ft_strlen(src)) - (ft_strlen(placeholder))
			+ (ft_strlen(value)));
	fusion = track(ft_calloc(1, size_malloc + 1));
	fusion_begin = fusion;
	data.fusion = fusion;
	data.src = src;
	data.placeholder = placeholder;
	data.value = value;
	fusion_creator_hd(&data);
	return (fusion_begin);
}

/**
 * @brief Performs complete fusion operation with cleanup.
 *
 * Coordinates the string fusion process while handling memory cleanup of
 * intermediate strings. Calls fusion_str_hd() for the actual operation and
 * ensures all input strings are properly freed afterwards.
 *
 * @param str The source string to modify.
 * @param placeholder The text to replace in the source string.
 * @param expanded_value The replacement text.
 * @return Resulting fused string, or NULL on error.
 * @note Frees all input strings before returning.
 */
char	*perform_fusion_hd(char *str, char *placeholder, char *expanded_value)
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
	fusion = fusion_str_hd(str, placeholder, expanded_value);
	cleanup_string_expansion(str, placeholder, expanded_value);
	return (fusion);
}
