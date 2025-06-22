/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fusion_str.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/29 08:09:24 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/07 10:25:29 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"



/**
 * @brief Validates fusion parameters and handles edge cases for string
 *        replacement
 * @details Performs early validation and edge case handling for string
 *          fusion operations. Returns appropriate results for empty strings,
 *          NULL parameters, and exact placeholder matches.
 *
 * @param src Source string to process (may be NULL)
 * @param placeholder Variable placeholder to replace (may be NULL)
 * @param value Replacement value string (may be NULL)
 * @return Newly allocated result string or NULL if validation indicates
 *         normal fusion should proceed
 *
 * @note Caller must free returned string if non-NULL
 * @note Returns NULL when normal fusion_str processing should continue
 * @note Handles complete placeholder replacement when src equals placeholder
 * @see fusion_str() for normal processing path
 *
 * @code
 * char *result = validate_fusion("$HOME", "HOME", "/home/user");
 * // Returns "/home/user" if src exactly matches placeholder
 * @endcode
 */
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

/**
 * @brief Checks if source string conditions require special handling
 * @details Determines if the combination of source, placeholder, and value
 *          parameters requires edge case processing rather than normal string
 *          fusion. Used to optimize fusion operations.
 *
 * @param src Source string to analyze (may be NULL)
 * @param place_h Placeholder variable name (may be NULL)
 * @param value Replacement value (may be NULL)
 * @return true if special handling needed, false for normal processing
 *
 * @note Used internally to route processing to validate_fusion()
 * @see validate_fusion() for edge case handling implementation
 * @see fusion_str() for normal processing path
 *
 * @code
 * if (is_src_same_as_place_h(src, placeholder, value))
 *     return (validate_fusion(src, placeholder, value));
 * @endcode
 */
static bool	is_src_same_as_place_h(char *src, char *place_h, char *value)
{
	return (!src || !value || src[0] == '\0' || !place_h || place_h[0] == '\0'
		|| (ft_strncmp(src, place_h, ft_strlen(src)) == 0
			&& ft_strlen(place_h) <= ft_strlen(src)));
}

/**
 * @brief Performs the actual character-by-character string fusion operation
 * @details Executes string replacement by copying characters from source to
 *          destination, substituting placeholder content with replacement
 *          value when placeholder position is reached.
 *
 * @param data Fusion operation data structure containing source, destination,
 *             placeholder position, and replacement value
 * @return void
 *
 * @note Modifies data->fusion pointer as it builds the result string
 * @note Handles '$' character skipping for variable syntax
 * @note Null-terminates the result string
 * @see fusion_str() for data structure setup and coordination
 *
 * @code
 * t_fusion_data data = {fusion, src, begin, placeholder, value};
 * fusion_creator(&data);  // Builds result in data.fusion
 * @endcode
 */
static void	fusion_creator(t_fusion_data *data)
{
	while (data->src && *data->src)
	{
		if(*data->src == '$' && data->src < data->begin)
		{
			data->src++;
		}
		else if (data->src == data->begin)
		{
			data->src += ft_strlen(data->placeholder);
			if (*data->value)
				ft_memcpy(data->fusion, data->value, ft_strlen(data->value));
			data->fusion += ft_strlen(data->value);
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
 * @details Orchestrates the complete string replacement process by locating
 *          placeholder position, calculating memory requirements, and
 *          delegating character copying to fusion_creator().
 *
 * @param src Source string containing placeholder (must be null-terminated)
 * @param placeholder Variable name to locate and replace
 * @param value Replacement string value
 * @return Newly allocated string with placeholder replaced by value
 *
 * @note Caller must free returned string
 * @note Uses w_malloc() for memory allocation (wrapper function)
 * @note Returns copy of original string if placeholder not found
 * @see fusion_creator() for character-level processing
 * @see validate_fusion() for edge case handling
 *
 * @code
 * char *result = fusion_str("Hello $USER", "USER", "john");
 * // Returns "Hello john"
 * free(result);
 * @endcode
 */
static char	*fusion_str(char *src, char *placeholder, char *value)
{
	char			*begin;
	char			*fusion;
	char			*fusion_begin;
	size_t			size_malloc;
	t_fusion_data	data;

	if (is_src_same_as_place_h(src, placeholder, value))
		return (validate_fusion(src, placeholder, value));
	begin = src;	//fix this :this finds the first occurrence of placeholder in src but not the valid one
	if (!begin)
		return (ft_strdup(src));
	go_to_valid_dollar_pos(&begin);
	//begin++;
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
