/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_without_args.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 18:19:51 by vpoka             #+#    #+#             */
/*   Updated: 2025/04/26 22:01:53 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/builtins.h"

static void	sort_alphabetically(int array_length, char ***array)
{
	char	current_str;
	int		sorted_till;
	int		array_position;

	sorted_till = -1;
	array_position = 0;
	while (sorted_till < array_length)
	{
		
	}
	//sort it alphabetically (ft_strncmp)
}

/**
 * @brief Prints all environment variables to standard output
 *
 * This function iterates through the environment variables array and
 * prints each one in the format used by the export command (NAME="VALUE").
 *
 * @param envp Null-terminated array of environment variable strings
 * @return int Returns 0 on success, non-zero on failure
 */
int	print_all(const char **envp)
{
	char	**envp_copy;
	int		envp_position;
	
	envp_copy = duplicate_str_array(envp);
	if (!envp_copy)
		return (1);
	sort_alphabetically(get_array_length(envp_copy), &envp_copy);
	envp_position = 0;
	while (envp_copy[envp_position])
	{
		printf("declare -x %s\n", envp_copy[envp_position]);
		envp_position++;
	}
	return (0);
}
