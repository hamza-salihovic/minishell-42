/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_setup.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 16:30:10 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/24 14:15:34 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

/**
 * @brief Finds the next heredoc redirection in the command chain.
 *
 * Iterates through the command chain and their redirections to locate
 * the next redirection of type TOKEN_REDIR_HEREDOC. Updates the provided
 * pointers to point to the command and redirection where the heredoc
 * was found. If no heredoc is found in the current command's redirections,
 * the function advances to the next command in the chain.
 *
 * @param command_ptr A pointer to a pointer to the current command being
 *                    examined. Will be updated to point to the command
 *                    containing the found heredoc redirection.
 * @param redirect_ptr A pointer to a pointer to the current redirection
 *                     being examined. Will be updated to point to the
 *                     found heredoc redirection.
 * @return SUCCESS (0) if a heredoc redirection is found, ERROR (1) if
 *         no heredoc redirection is found or if either pointer parameter
 *         is NULL.
 * @note The function modifies the pointed-to pointers to advance through
 *       the command chain and redirection lists. Both command_ptr and
 *       redirect_ptr must be valid non-NULL pointers to pointers.
 */
int	next_heredoc_redir(t_command **command_ptr, t_redir **redirect_ptr)
{
	if (!command_ptr || !redirect_ptr)
		return (ERROR);
	while ((*command_ptr))
	{
		while ((*redirect_ptr))
		{
			if ((*redirect_ptr)->type == TOKEN_REDIR_HEREDOC)
				return (SUCCESS);
			(*redirect_ptr) = (*redirect_ptr)->next;
		}
		(*command_ptr) = (*command_ptr)->next;
		if ((*command_ptr))
			(*redirect_ptr) = (*command_ptr)->redirects;
	}
	return (ERROR);
}

/**
 * @brief Counts the total number of heredoc redirections in the command chain.
 *
 * Traverses the entire command chain and counts all redirections of type
 * TOKEN_REDIR_HEREDOC. This function is used to determine the size of
 * the array needed to store heredoc filenames during setup.
 *
 * @param command A pointer to the first command in the command chain.
 *                If NULL, the function returns 0.
 * @return The total number of heredoc redirections found in the command
 *         chain. Returns 0 if no heredocs are found or if command is NULL.
 * @note This function uses next_heredoc_redir() internally to iterate
 *       through all heredoc redirections. It does not modify the command
 *       chain structure.
 * @see next_heredoc_redir()
 */
int	count_heredocs(t_command *command)
{
	t_command	*current_command;
	t_redir		*current_redirect;
	int			heredoc_counter;

	if (!command)
		return (0);
	heredoc_counter = 0;
	current_command = command;
	current_redirect = current_command->redirects;
	while (next_heredoc_redir(&current_command, &current_redirect) == SUCCESS)
	{
		heredoc_counter++;
		current_redirect = current_redirect->next;
	}
	return (heredoc_counter);
}

/**
 * @brief Allocates memory for an array of heredoc filenames.
 *
 * Determines the number of heredocs in the command chain and allocates
 * a null-terminated array of character pointers to hold the heredoc
 * filenames. The array size is determined by count_heredocs() plus one
 * for the NULL terminator.
 *
 * @param command A pointer to the first command in the command chain.
 *                Used to count the total number of heredocs needed.
 * @return A pointer to the allocated array of character pointers on
 *         success, NULL if no heredocs are found or if memory allocation
 *         fails.
 * @note Calls std_error() with MEM_FAIL and returns the allocated array
 *       (which may be NULL) if ft_calloc() fails. The caller is
 *       responsible for freeing the returned array.
 * @see count_heredocs()
 */
static char	**allocate_heredoc_array(t_command *command)
{
	char	**heredoc_array;
	int		heredoc_count;

	heredoc_count = count_heredocs(command);
	if (heredoc_count < 1)
		return (NULL);
	heredoc_array = track(ft_calloc(heredoc_count + 1, sizeof(char *)));
	return (heredoc_array);
}

/**
 * @brief Sets up all heredoc files for the command chain.
 *
 * Processes all heredoc redirections in the command chain by creating
 * temporary files for each heredoc and storing their filenames in an
 * array. The function iterates through all commands and their redirections,
 * calling the heredoc() function for each TOKEN_REDIR_HEREDOC found.
 *
 * @param command A pointer to the first command in the command chain.
 *                If NULL, the function returns NULL immediately.
 * @return A null-terminated array of strings containing the filenames
 *         of all created heredoc files on success, NULL on failure or
 *         if no heredocs are found.
 * @note If any heredoc creation fails, the function calls
 *       heredoc_cleanup() to remove all previously created files and
 *       returns NULL. The caller is responsible for cleanup using
 *       heredoc_cleanup() when the heredoc files are no longer needed.
 * @warning The returned array and all heredoc files must be properly
 *          cleaned up to avoid resource leaks and temporary file
 *          accumulation.
 * @see heredoc()
 * @see heredoc_cleanup()
 * @see allocate_heredoc_array()
 */
char	**setup_heredocs(t_command *command, char **env)
{
	t_command	*current_command;
	t_redir		*current_redirect;
	char		**file_names;
	int			file_index;

	if (!command)
		return (NULL);
	file_names = allocate_heredoc_array(command);
	if (!file_names)
		return (NULL);
	file_index = 0;
	current_command = command;
	current_redirect = current_command->redirects;
	while (next_heredoc_redir(&current_command, &current_redirect) == SUCCESS)
	{
		if (heredoc(file_names + file_index, &current_redirect->filename, env))
		{
			heredoc_cleanup(&file_names);
			return (NULL);
		}
		file_index++;
		current_redirect = current_redirect->next;
	}
	return (file_names);
}
