/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_setup.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 16:30:10 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/28 20:03:29 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

/**
 * @brief Finds the next heredoc redirection in the command chain.
 *
 * Searches through the command chain starting from the given command and
 * redirect positions to locate the next heredoc redirection. The function
 * iterates through all redirections of each command until it finds a
 * TOKEN_REDIR_HEREDOC type or exhausts all commands.
 *
 * @param command A pointer to the current command in the command chain.
 *                Can be NULL, in which case the function returns ERROR.
 * @param redirect A pointer to the current redirection in the redirect
 *                 chain. Can be NULL, causing the function to move to
 *                 the next command.
 * @return SUCCESS (0) if a heredoc redirection is found, ERROR (1)
 *         otherwise.
 * @note The function modifies the traversal state but does not modify
 *       the actual command or redirect structures.
 */
int	next_heredoc_redirect(t_command *command, t_redir *redirect)
{
	while (command)
	{
		while (redirect)
		{
			if (redirect->type == TOKEN_REDIR_HEREDOC)
				return (SUCCESS);
			redirect = redirect->next;
		}
		command = command->next;
		if (command)
			redirect = command->redirects;
	}
	return (ERROR);
}

/**
 * @brief Counts the total number of heredoc redirections in command chain.
 *
 * Traverses the entire command chain and counts all redirections of type
 * TOKEN_REDIR_HEREDOC. This function is used to determine the size needed
 * for heredoc filename arrays during the setup phase.
 *
 * @param command A pointer to the first command in the command chain.
 *                If NULL, the function returns 0.
 * @return The total count of heredoc redirections found across all
 *         commands. Returns 0 if no heredocs are found or if the
 *         command parameter is NULL.
 * @note This function uses next_heredoc_redirect() internally to locate
 *       each heredoc redirection.
 */
int	count_heredocs(t_command *command)
{
	t_command	*current_command;
	t_redir		*current_redirect;
	int			heredoc_counter;

	heredoc_counter = 0;
	current_command = command;
	current_redirect = current_command->redirects;
	while (next_heredoc_redirect(current_command, current_redirect) == SUCCESS)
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
 */
static char	**allocate_heredoc_array(t_command *command)
{
	char	**heredoc_array;
	int		heredoc_count;

	heredoc_count = count_heredocs(command);
	if (heredoc_count < 1)
		return (NULL);
	heredoc_array = ft_calloc(heredoc_count + 1, sizeof(char *));
	if (!heredoc_array)
		std_error("execution: heredoc", MEM_FAIL);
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
 */
char	**setup_heredocs(t_command *command)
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
	while (next_heredoc_redirect(current_command, current_redirect) == SUCCESS)
	{
		if (heredoc(file_names + file_index, &(current_redirect->filename)))
		{
			heredoc_cleanup(&file_names);
			return (NULL);
		}
		file_index++;
		current_redirect = current_redirect->next;
	}
	return (file_names);
}
