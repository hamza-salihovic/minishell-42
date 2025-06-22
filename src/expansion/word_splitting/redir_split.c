/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_split.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 14:10:25 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/21 14:57:53 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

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
int	is_ambiguous_redirect(char *filename)
{
	char	**split_parts;
	int		word_count;

	if (!filename || !*filename)
		return (0);
	split_parts = split_unquoted_str(filename);
	if (!split_parts)
		return (0);
	word_count = 0;
	while (split_parts[word_count])
		word_count++;
	free_string_array(split_parts);
	return (word_count > 1);
}

/**
 * @brief Validates redirection filename for ambiguous redirect errors
 * @details Checks if a redirection filename would result in multiple words
 *          after expansion and word splitting. Prints error message and
 *          returns error status for ambiguous redirects.
 *
 * @param redir Pointer to redirection structure to validate
 * @return SUCCESS (0) if filename is valid, ERROR (1) if ambiguous
 *
 * @note Prints "ambiguous redirect" error message to stderr
 * @note Returns SUCCESS for NULL input or missing filename
 * @note Should be called after variable expansion but before file operations
 */
int	validate_redir_filename(t_redir *redir)
{
	if (!redir || !redir->filename)
		return (SUCCESS);
	if (is_ambiguous_redirect(redir->filename))
	{
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		ft_putstr_fd(redir->filename, STDERR_FILENO);
		ft_putstr_fd(": ambiguous redirect\n", STDERR_FILENO);
		return (ERROR);
	}
	return (SUCCESS);
}
