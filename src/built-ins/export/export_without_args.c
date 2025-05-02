/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_without_args.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 18:19:51 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/02 18:32:47 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/builtins.h"

/**
 * @brief Finds the index of the lexicographically smallest string in an array.
 *
 * Iterates through the array starting from `start_index` and compares strings
 * lexicographically to find the smallest one.
 *
 * @param start_index The index in the array from where to start searching.
 * @param array The array of strings to search within.
 * @return The index of the smallest string found relative to the start of the
 *         array.
 */
static int	find_smallest_index(int start_index, char **array)
{
	int		smallest_index;
	int		current_index;
	size_t	longest_str;
	size_t	smallest_index_len;

	smallest_index = start_index;
	current_index = start_index + 1;
	smallest_index_len = ft_strlen(array[smallest_index]);
	while (array[current_index])
	{
		longest_str = ft_strlen(array[current_index]);
		if (longest_str < smallest_index_len)
			longest_str = smallest_index_len;
		if (ft_strncmp(array[current_index], array[smallest_index],
				longest_str) < 0)
		{
			smallest_index = current_index;
			smallest_index_len = ft_strlen(array[smallest_index]);
		}
		current_index++;
	}
	return (smallest_index);
}

/**
 * @brief Sorts an array of strings lexicographically in place.
 *
 * Uses a selection sort algorithm. It repeatedly finds the smallest remaining
 * element and swaps it into its correct sorted position.
 *
 * @param array_ptr A pointer to the array of strings to be sorted. The array
 *                  is modified directly.
 * @return void
 */
static void	sort_alphabetically(char ***array_ptr)
{
	char	**array;
	char	*tmp_str;
	int		current_sort_position;
	int		smallest_index;

	array = *array_ptr;
	current_sort_position = 0;
	while (array[current_sort_position])
	{
		smallest_index = find_smallest_index(current_sort_position, array);
		if (smallest_index > current_sort_position)
		{
			tmp_str = array[smallest_index];
			array[smallest_index] = array[current_sort_position];
			array[current_sort_position] = tmp_str;
		}
		current_sort_position++;
	}
}

/**
 * @brief Prints all environment variables sorted alphabetically.
 *
 * Duplicates the environment variable array, sorts the copy alphabetically,
 * and then prints each variable prefixed with "declare -x ".
 *
 * @param envp The array of environment variable strings (e.g., "KEY=VALUE").
 * @return 0 on success, 1 if memory allocation for the copy fails.
 * @note The function relies on `duplicate_str_array` to create a modifiable
 *       copy of the environment variables. The original `envp` is not modified.
 */
int	print_all(const char **envp)
{
	char	**envp_copy;
	int		envp_position;
	int		key_len;

	envp_copy = duplicate_str_array(envp);
	if (!envp_copy)
		return (std_error("export: export_without_args.c/103", FAIL_MEM));
	sort_alphabetically(&envp_copy);
	envp_position = 0;
	while (envp_copy[envp_position])
	{
		key_len = 0;
		while (envp_copy[envp_position][key_len]
				&& envp_copy[envp_position][key_len] != '=')
			key_len++;
		printf("declare -x ");
		printf("%.*s", key_len, envp_copy[envp_position]);
		if (envp_copy[envp_position][key_len] == '=')
			printf("=\"%s\"\n", (envp_copy[envp_position] + key_len + 1));
		envp_position++;
	}
	free_ptr_array((void **)envp_copy);
	return (0);
}
