/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 16:44:03 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/02 21:40:53 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

/**
 * @brief Expands environment variables and escape sequences in a string.
 *
 * This function processes a string to expand environment variables and
 * handle escape sequences. Currently serves as a placeholder for future
 * implementation of variable expansion functionality in heredoc contexts.
 *
 * @param str The input string to be expanded for environment variables
 *            and escape sequences.
 *
 * @return A pointer to the expanded string. Currently returns the input
 *         string unchanged as this is a placeholder implementation.
 *
 * @note This is a placeholder function that will be implemented in the
 *       future. Currently returns the input string without modification.
 * @note The caller should not free the returned pointer if it points to
 *       the same memory as the input parameter.
 */
char	*expand_str(char *str)
{
	return (str);
}

/**
 * @brief Checks if the input matches the heredoc delimiter.
 *
 * This static helper function performs an exact, case-sensitive comparison
 * between the user input line and the specified delimiter string to
 * determine if the end of the heredoc input sequence has been reached.
 * The function uses ft_strncmp with the length of the input plus one to
 * ensure complete string matching including the null terminator.
 *
 * @param input The string entered by the user from readline input.
 * @param delimiter The delimiter string that marks the end of heredoc input.
 * @return true if input matches the delimiter exactly, false otherwise.
 * @note Returns false if either input or delimiter is NULL or empty.
 * @note The comparison includes the null terminator to prevent partial
 *       matches with longer strings.
 */
static bool	matches_heredoc_delimiter(char *input, char *delimiter)
{
	if (!input || !*input || !delimiter || !*delimiter)
		return (false);
	if (ft_strncmp(input, delimiter, (ft_strlen(input) + 1)) == 0)
		return (true);
	return (false);
}

/**
 * @brief Handles signal processing during heredoc input operations.
 *
 * This function manages the behavior of various signals that can occur
 * during heredoc input processing, including EOF (CTRL+D), interrupt
 * signals (CTRL+C), and quit signals (CTRL+\).
 *
 * @return An integer status code indicating the result of signal handling.
 *         Returns SUCCESS for normal completion, or
 *         ERROR for interrupt conditions.
 *
 * @note CTRL+D (EOF) results in an error message and normal exit with
 *       HEREDOC_EOF status.
 * @note CTRL+C (SIGINT) results in failure exit with ERROR status.
 * @note CTRL+\ (SIGQUIT) is ignored and returns SUCCESS status.
 */
int	handle_heredoc_signals(char *delimiter, char *input)
{
	if (g_exit_status == (128 + SIGINT))
	{
		g_exit_status = 0;
		return (128 + SIGINT);
	}
	if (!input)
	{
		ft_putstr_fd("minishell: here-document delimited ", STDOUT_FILENO);
		ft_putstr_fd("by end-of-file (wanted: ", STDOUT_FILENO);
		ft_putstr_fd(delimiter, STDOUT_FILENO);
		ft_putendl_fd(")", STDOUT_FILENO);
		return (SUCCESS);
	}
	if (matches_heredoc_delimiter(input, delimiter))
		return (SUCCESS);
	return (HEREDOC_CONTINUE);
}

/**
 * @brief Checks if a string contains single or double quote characters.
 *
 * This function scans through the provided string to determine whether
 * it contains any quote characters (single quotes or double quotes).
 * This is typically used to determine if quote removal processing is
 * needed for heredoc delimiters.
 *
 * @param str The string to be checked for the presence of quote
 *            characters. Can be NULL.
 *
 * @return true if the string contains at least one single quote (') or
 *         double quote (") character, false if no quotes are found or
 *         if the input string is NULL.
 */
bool	has_quotes(char *str)
{
	int	char_index;

	if (!str)
		return (false);
	char_index = 0;
	while (str[char_index])
	{
		if (str[char_index] == '\"' || str[char_index] == '\'')
			return (true);
		char_index++;
	}
	return (false);
}

/**
 * @brief Cleans up heredoc temporary files and deallocates memory.
 *
 * This function removes all temporary files created during heredoc
 * processing by unlinking them from the filesystem, then frees the
 * memory allocated for the filename array. It provides comprehensive
 * cleanup of heredoc-related resources.
 *
 * @param file_names_ptr A pointer to a pointer to a NULL-terminated
 *                       array of strings containing heredoc filenames
 *                       to be cleaned up. The pointer is set to NULL
 *                       after cleanup.
 *
 * @return SUCCESS if all files were successfully removed and memory
 *         was freed, or ERROR if any file removal operation failed.
 *         Returns SUCCESS immediately if file_names_ptr or its
 *         dereferenced value is NULL.
 *
 * @note This function attempts to remove all files even if some
 *       unlink operations fail, ensuring maximum cleanup.
 * @note Error messages are displayed via custom_perror for any
 *       failed unlink operations.
 * @note The file_names_ptr parameter is invalidated after this
 *       function call as the memory is freed.
 */
int	heredoc_cleanup(char ***file_names_ptr)
{
	char	**file_names;
	int		file_index;
	int		exit_code;

	exit_code = SUCCESS;
	if (!file_names_ptr || !*file_names_ptr)
		return (exit_code);
	file_index = 0;
	file_names = *file_names_ptr;
	while (file_names[file_index])
	{
		if (unlink(file_names[file_index]) == -1)
			exit_code = custom_perror("execution", "heredoc", ERROR);
		file_index++;
	}
	free_pointer_array((void **)(*file_names_ptr));
	return (exit_code);
}
