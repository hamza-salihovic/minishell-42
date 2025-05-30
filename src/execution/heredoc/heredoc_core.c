/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_core.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 19:56:44 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/29 19:41:59 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

/**
 * @brief Processes user input for heredoc until delimiter is encountered.
 *
 * This static function handles the interactive input phase of heredoc
 * processing. It continuously reads lines from the user using readline,
 * optionally expands variables if expansion is enabled, and writes each
 * line to the specified file descriptor. The function terminates when
 * the delimiter is matched, EOF is encountered, or an error occurs.
 *
 * @param expand Boolean flag indicating whether variable expansion should
 *               be performed on input lines (1 for expand, 0 for literal).
 * @param fd The file descriptor of the temporary file where heredoc content
 *           is written.
 * @param delimiter The delimiter string that terminates heredoc input.
 *
 * @return SUCCESS (0) on completion, or ERROR (1) on failure.
 *
 * @note Each input line is automatically freed after processing.
 * @note Variable expansion is performed using expand_str() function.
 * @note Handles readline returning NULL (EOF condition) via signal handler.
 */
static int	process_heredoc_input(int expand, int fd, char *delimiter)
{
	char	*input;
	int		exit_code;

	exit_code = HEREDOC_CONTINUE;
	while (exit_code == HEREDOC_CONTINUE)
	{
		input = readline("here-document> ");
		if (g_exit_status == (128 + SIGINT))
		{
			g_exit_status = 0;
			if (input)
				free(input);
			exit_code = 128 + SIGINT;
			break ;
		}
		exit_code = handle_heredoc_signals(delimiter, input);
		if (expand)
		{
			input = expand_str(input);
			if (!input)
				exit_code = ERROR;
		}
		if (input)
		{
			if (exit_code == HEREDOC_CONTINUE)
				ft_putendl_fd(input, fd);
			free(input);
		}
	}
	return (exit_code);
}

/**
 * @brief Initializes heredoc processing by setting up file and expansion.
 *
 * This static function performs the initial setup required for heredoc
 * processing. It generates a unique temporary filename, opens the file
 * for writing, determines whether variable expansion should be enabled
 * based on quote presence in the delimiter, and removes quotes from
 * the delimiter if expansion is enabled.
 *
 * @param fd Pointer to integer where the opened file descriptor will be
 *           stored.
 * @param delimiter Pointer to the delimiter string pointer, which may be
 *                  modified by quote removal.
 * @param file_name Pointer to string pointer where the generated filename
 *                  will be stored.
 *
 * @return 1 if variable expansion should be enabled, 0 if expansion should
 *         be disabled, or -1 on error.
 *
 * @note Creates a temporary file with O_CREAT and O_WRONLY flags.
 * @note Variable expansion is disabled when the delimiter contains quotes.
 * @note On error, the file descriptor is properly closed and resources
 *       are cleaned up.
 */
static int	heredoc_initialization(int *fd, char **delimiter, char **file_name)
{
	bool	expand;

	*file_name = generate_unique_heredoc_filename();
	if (!*file_name)
		return (-1);
	*fd = open(*file_name, O_CREAT | O_WRONLY);
	if (*fd == -1)
		return (custom_perror("execution: heredoc", NULL, -1));
	expand = !has_quotes(*delimiter);
	remove_quotes(delimiter);
	if (!delimiter || !(*delimiter))
	{
		better_close(fd);
		return (-1);
	}
	if (expand)
		return (1);
	return (0);
}

/**
 * @brief Creates a heredoc with the specified delimiter.
 *
 * This function implements the complete heredoc functionality by reading
 * input lines from the user until a line matching the delimiter is
 * encountered. The collected lines are written to a temporary file,
 * with optional variable expansion based on whether the delimiter
 * contains quotes. The function handles all aspects of heredoc processing
 * including initialization, input collection, and cleanup.
 *
 * @param file_name_ptr Pointer to string pointer where the generated
 *                      temporary filename will be stored for later access.
 * @param delimiter Pointer to the delimiter string pointer that marks the
 *                  end of heredoc input. May be modified during processing
 *                  for quote removal.
 *
 * @return SUCCESS on successful heredoc creation, or error code on failure.
 *
 * @note The caller is responsible for freeing the returned filename string.
 * @note Creates a temporary file in the current directory with a unique name.
 * @note Variable expansion is performed unless the delimiter is quoted.
 * @note Properly handles readline EOF conditions and signal interruptions.
 * @note The temporary file descriptor is automatically closed before return.
 *
 * @warning The returned filename string must be freed by the caller to
 *          prevent memory leaks.
 */
int	heredoc(char **file_name_ptr, char **delimiter)
{
	int		exit_code; 
	int		expand;
	int		fd;

	if (!delimiter || !*delimiter || !file_name_ptr)
		return (ERROR);
	expand = heredoc_initialization(&fd, delimiter, file_name_ptr);
	if (expand == -1)
		return (ERROR);
	rl_on_new_line();
	exit_code = process_heredoc_input(expand, fd, *delimiter);
	rl_on_new_line();
	better_close(&fd);
	return (exit_code);
}
