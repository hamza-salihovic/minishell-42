/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_file_handlers.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 19:33:40 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/23 19:47:17 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Validates if a redirection is invalid due to ambiguous expansion.
 *
 * This function checks whether a redirection should be considered invalid
 * based on the ambiguous redirection flag. If the redirection is not
 * ambiguous, it returns false. Otherwise, it displays an error message
 * and returns true to indicate the redirection is invalid.
 *
 * @param redirect A pointer to the redirection structure to validate.
 *                 Must contain a valid is_ambiguous_re flag and filename.
 *
 * @return Returns true if the redirection is invalid due to ambiguous
 *         expansion, false if the redirection is valid.
 */
bool	is_invalidate_redir(t_redir *redirect)
{
	if (redirect->is_ambiguous_re == false)
		return (false);
	custom_error(redirect->filename, "ambiguous redirect");
	return (true);
}

/**
 * @brief Opens a file for redirection based on the redirection type.
 *
 * This function opens the appropriate file for redirection operations
 * depending on the type of redirection specified. It handles input
 * redirection, output redirection, append redirection, and heredoc
 * redirection. For heredoc redirections, it uses the temporary heredoc
 * files generated during parsing and increments the heredoc index.
 *
 * @param redirects A pointer to the redirection structure containing the
 *                  redirection type and filename information.
 * @param exec A pointer to the executor structure containing heredoc
 *             filenames and the current heredoc index.
 *
 * @return Returns the file descriptor of the opened file on success,
 *         or -1 if no matching redirection type is found or if the
 *         file cannot be opened.
 *
 * @note The function creates files with permissions 0644 for output
 *       and append redirections. For heredoc redirections, the
 *       heredoc_index is automatically incremented.
 */
int	open_redir_file(t_redir *redirects, t_executor *exec)
{
	int	fd;

	fd = -1;
	if (redirects->type == TOKEN_REDIR_HEREDOC
		&& exec->heredoc_filename[exec->heredoc_index])
	{
		fd = open(exec->heredoc_filename[exec->heredoc_index], O_RDONLY);
		exec->heredoc_index++;
	}
	else if (redirects->type == TOKEN_REDIR_IN)
		fd = open(redirects->filename, O_RDONLY);
	else if (redirects->type == TOKEN_REDIR_OUT)
		fd = open(redirects->filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	else if (redirects->type == TOKEN_REDIR_APPEND)
		fd = open(redirects->filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
	return (fd);
}
