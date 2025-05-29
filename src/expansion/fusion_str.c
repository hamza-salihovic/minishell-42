/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fusion_str.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/29 08:09:24 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/29 08:14:39 by hasaliho         ###   ########.fr       */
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

/**
 * @brief Replaces variable placeholder with expanded value in source string
 * @details Performs string substitution by locating placeholder and replacing
 *          with value. Handles memory allocation and string reconstruction
 *          with proper size calculation.
 *
 * @param src Original string containing placeholder (must be null-terminated)
 * @param placeholder Variable placeholder to replace (e.g., "$HOME")
 * @param value Replacement value string (must be null-terminated)
 * @return Newly allocated string with substitution performed
 *
 * @note Caller must free returned string
 * @note Returns duplicated src if placeholder not found
 * @note Returns empty string if value is NULL or src is empty
 * @note Uses w_malloc() for memory allocation (wrapper function)
 * @see update_expanded_str() for integration in expansion pipeline
 *
 * @code
 * char *result = fusion_str("echo $HOME/file", "$HOME", "/home/user");
 * // Returns "echo /home/user/file"
 * free(result);
 * @endcode
 */
char	*fusion_str(char *src, char *placeholder, char *value)
{
	char	*begin;
	char	*fusion;
	char	*fusion_begin;
	size_t	size_malloc;

	if (is_src_same_as_place_h(src, placeholder, value))
		return (validate_fusion(src, placeholder, value));
	begin = ft_strnstr(src, placeholder, ft_strlen(src));
	if (!begin)
		return (ft_strdup(src));
	size_malloc = ((ft_strlen(src)) - (ft_strlen(placeholder))
			+ (ft_strlen(value)));
	fusion = w_malloc(size_malloc + 1);
	fusion_begin = fusion;
	while (src && *src)
	{
		if (src < begin && *src == '$')
			src++;
		if (src == begin)
		{
			src += ft_strlen(placeholder);
			if (*value)
				ft_memcpy(fusion, value, ft_strlen(value));
			fusion += ft_strlen(value);
		}
		if (!*src)
			break ;
		*fusion++ = *src++;
	}
	*fusion = '\0';
	return (fusion_begin);
}
