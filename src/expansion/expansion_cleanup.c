/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_cleanup.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 16:53:00 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/22 11:55:14 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Safely deallocates expansion-related string resources
 * @details Performs safe cleanup of dynamically allocated strings used in
 *          variable expansion process. Each pointer is checked for NULL
 *          before deallocation to prevent segmentation faults.
 *
 * @param str Original string pointer (may be NULL)
 * @param placeholder Variable name string pointer (may be NULL)
 * @param expanded_str Expanded value string pointer (may be NULL)
 * @return void
 *
 * @note All parameters can safely be NULL (no-op for NULL pointers)
 * @note Used throughout expansion pipeline for consistent memory management
 * @note Does not modify pointer values after deallocation
 * @see cleanup_expansion_and_str_return() for return value coordination
 *
 * @code
 * cleanup_string_expansion(original, variable, value);
 * // All three strings freed if non-NULL
 * @endcode
 */
void	cleanup_string_expansion(char *str, char *placeholder,
		char *expanded_str)
{
	if (str)
		w_free(str);
	if (placeholder)
		w_free(placeholder);
	if (expanded_str)
		w_free(expanded_str);
}

/**
 * @brief Performs selective cleanup and returns original string
 * @details Cleans up placeholder and expanded_str while preserving the
 *          original string for return. Used in error conditions where
 *          expansion fails but original string should be retained.
 *
 * @param str Original string to preserve and return (not freed)
 * @param placeholder Variable name string to deallocate (may be NULL)
 * @param expanded_str Expanded value string to deallocate (may be NULL)
 * @return The original str parameter unchanged
 *
 * @note Original str parameter is never freed by this function
 * @note Placeholder and expanded_str are safely deallocated if non-NULL
 * @note Used for graceful error handling in expansion pipeline
 * @see update_expanded_str() for usage in expansion failure scenarios
 *
 * @code
 * return (cleanup_expansion_and_str_return(str, placeholder, NULL));
 * // Returns str, frees placeholder
 * @endcode
 */
char	*cleanup_expansion_and_str_return(char *str, char *placeholder,
		char *expanded_str)
{
	cleanup_string_expansion(NULL, placeholder, expanded_str);
	return (str);
}
