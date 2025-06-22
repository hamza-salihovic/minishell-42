/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arrays.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 18:33:41 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/20 14:43:32 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Calculates the length of a NULL-terminated array.
 *
 * Iterates through the array until a NULL pointer is encountered.
 *
 * @param array The NULL-terminated array of pointers.
 * @return The number of elements in the array (excluding the NULL terminator).
 */
int	count_array_elements(const void **array)
{
	int	element_count;

	element_count = 0;
	while (array && array[element_count])
		element_count++;
	return (element_count);
}

/**
 * @brief Frees a dynamically allocated array of pointers.
 *
 * Iterates through the array, freeing each element, and then frees the
 * array itself. Sets freed pointers to NULL.
 *
 * @param array The NULL-terminated array of pointers to free.
 * @return void
 * @note Assumes each element and the array itself were dynamically allocated.
 * @note Does null pointer checks.
 */
void	free_pointer_array(void **array)
{
	int	array_index;

	if (!array)
		return ;
	array_index = 0;
	while (array[array_index])
	{
		w_free(array[array_index]);
		array[array_index] = NULL;
		array_index++;
	}
	w_free(array);
	array = NULL;
}

/**
 * @brief Creates a deep copy of a NULL-terminated string array.
 *
 * Allocates memory for a new array and duplicates each string from the
 * source array into the new array. Handles potential allocation failures
 * during duplication by freeing already allocated memory.
 *
 * @param array The NULL-terminated string array to duplicate.
 * @return A new NULL-terminated string array, or NULL if allocation fails.
 * @note The caller is responsible for freeing the returned array using
 *       `free_pointer_array` or a similar function.
 */
char	**deep_copy_string_array(const char **array)
{
	char	**duplicated_array;
	int		array_size;
	int		array_index;

	if (!array)
		return (NULL);
	array_size = count_array_elements((const void **)array);
	duplicated_array = track(ft_calloc(array_size + 1, sizeof(char *)));
	if (!duplicated_array)
		return (NULL);
	array_index = 0;
	while (array[array_index])
	{
		duplicated_array[array_index] = track(ft_strdup(array[array_index]));
		if (!duplicated_array[array_index])
		{
			free_pointer_array((void **)duplicated_array);
			return (NULL);
		}
		array_index++;
	}
	return (duplicated_array);
}
