/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arrays.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 18:33:41 by vpoka             #+#    #+#             */
/*   Updated: 2025/04/26 18:38:51 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/builtins.h"

/**
 * @brief Calculates the length of a NULL-terminated array
 *
 * This function counts the number of elements in an array of pointers
 * until it encounters a NULL pointer which marks the end of the array.
 *
 * @param array A NULL-terminated array of pointers
 * @return The number of elements in the array (excluding the NULL terminator)
 */
int	get_array_length(const void **array)
{
	int	length;

	length = 0;
	while (array && array[length])
		length++;
	return (length);
}
