/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_split.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 14:10:25 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/25 14:11:28 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

static void	join_split_to_one_helper(char **s1, char *s2)
{
	char	*result;

	result = track(ft_strjoin(*s1, s2));
	w_free(*s1);
	*s1 = result;
}

static char	*join_split_to_one(char **split)
{
	size_t	i;
	char	*result;

	i = 0;
	result = track(ft_strdup(""));
	while (split[i])
	{
		join_split_to_one_helper(&result, split[i]);
		if ((split[i + 1]))
			join_split_to_one_helper(&result, " ");
		i++;
	}
	return (result);
}

/**
 * @brief Checks if a redirection filename is ambiguous after word splitting
 * @details Determines if a filename would expand to multiple words, which
 *          constitutes an ambiguous redirect error in bash-compatible shells
 *
 * @param filename The filename string to check (after expansion)
 * @return 1 if ambiguous (multiple words), 0 if not ambiguous
 *
 * @note Returns 0 for NULL or empty filenames
 * @note Uses split_unquoted_str() to determine word count
 */
int	is_ambiguous_redirect(char **filename)
{
	char	**split_parts;
	int		word_count;

	if (!filename || !*filename)
		return (TRUE);
	split_parts = split_unquoted_str(*filename);
	if (!split_parts)
		return (TRUE);
	word_count = 0;
	while (split_parts[word_count])
		word_count++;
	w_free(*filename);
	*filename = join_split_to_one(split_parts);
	return (word_count > 1);
}

/**
 * @brief Validates redirection filename for ambiguous redirect errors
 *
 * @details This function checks whether a redirection filename would expand to
 *          multiple words after variable expansion and word splitting, which
 *          constitutes an "ambiguous redirect" error in bash-compatible shells.
 *          When a filename expands to multiple words (e.g., when a variable
 *          contains spaces), the shell cannot determine which file to redirect
 *          to, resulting in an error condition.
 *
 * @param redir Pointer to t_redir structure containing the filename to validate
 *
 * @return SUCCESS (0) if the filename is valid (single word or NULL/empty)
 * @return ERROR (1) if the filename is ambiguous (expands to multiple words)
 *
 * @behavior
 *   - Sets redir->is_ambiguous_re to TRUE when ambiguous redirect is detected
 *   - Does NOT print error messages (error handling is done elsewhere)
 *   - Treats NULL or empty filenames as valid (non-ambiguous)
 *
 * @example
 *   VAR="file1 file2"
 *   echo "test" > $VAR  # This would trigger ambiguous redirect
 *
 * @note This function should be called after variable expansion but before
 *       attempting file operations
 * @note Uses is_ambiguous_redirect() internally to perform the actual check
 */
int	validate_redir_filename(t_redir *redir)
{
	if (!redir || !redir->filename)
		return (SUCCESS);
	if (is_ambiguous_redirect(&redir->filename)
		|| ft_strlen(redir->filename) == 0)
	{
		redir->is_ambiguous_re = true;
		return (ERROR);
	}
	return (SUCCESS);
}
