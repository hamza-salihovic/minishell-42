/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arrays.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 18:33:41 by vpoka             #+#    #+#             */
/*   Updated: 2025/04/29 15:16:43 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/builtins.h"

/**
 * @brief Calculates the length of a NULL-terminated array.
 *
 * Iterates through the array until a NULL pointer is encountered.
 *
 * @param array The NULL-terminated array of pointers.
 * @return The number of elements in the array (excluding the NULL terminator).
 */
int	get_array_length(const void **array)
{
	int	length;

	length = 0;
	while (array && array[length])
		length++;
	return (length);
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
 */
void	free_ptr_array(void **array)
{
	int	array_position;

	array_position = 0;
	if (array)
	{
		while (array[array_position])
		{
			free(array[array_position]);
			array[array_position] = NULL;
			array_position++;
		}
		free(array);
		array = NULL;
	}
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
 *       `free_ptr_array` or a similar function.
 */
char	**duplicate_str_array(const char **array)
{
	char	**copy;
	int		array_size;
	int		array_position;

	if (!array)
		return (NULL);
	array_size = get_array_length((const void **)array);
	copy = ft_calloc(array_size + 1, sizeof(char *));
	if (!copy)
		return (NULL);
	array_position = 0;
	while (array[array_position])
	{
		copy[array_position] = ft_strdup(array[array_position]);
		if (!copy[array_position])
		{
			free_ptr_array((void **)copy);
			return (NULL);
		}
		array_position++;
	}
	return (copy);
}

/**
 * @brief Finds position of environment variable in array
 *
 * Searches envp array for variable matching var name (up to '=' character).
 *
 * @param var Variable name to search for
 * @param envp Array of environment variables to search
 * @return int Index of variable if found, -1 otherwise
 */
int	get_var_pos(char *var, const char **envp)
{
	int	pos;
	int	var_length;

	pos = 0;
	var_length = ft_strlen(var);
	while (envp[pos])
	{
		if (ft_strncmp(envp[pos], var, var_length) == 0
			&& envp[pos][var_length] == '=')
			return (pos);
		pos++;
	}
	return (-1);
}
