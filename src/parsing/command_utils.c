/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 15:01:52 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/22 12:02:13 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Counts word tokens in command sequence for argument allocation
 * @details Traverses token list until pipe, counting word tokens while
 *          skipping redirection operators and their filenames
 *
 * @param start First token of command sequence
 * @return Number of word tokens, or -1 on malformed redirection
 *
 * @note Returns -1 if redirection lacks filename token
 * @note Stops counting at pipe token or end of list
 * @see init_command(), is_redirection()
 */
static int	count_command_args(t_token *start)
{
	int		count;
	t_token	*current;

	count = 0;
	current = start;
	while (current && current->type != TOKEN_PIPE)
	{
		if (is_redirection(current->type))
		{
			if (!current->next || current->next->type != TOKEN_WORD)
				return (-1);
			current = current->next;
		}
		else if (current->type == TOKEN_WORD)
		{
			count++;
			current = current->next;
		}
	}
	return (count);
}

/**
 * @brief Initializes command structure with pre-allocated argument array
 * @details Counts arguments in token sequence, allocates command structure
 *          with appropriately sized NULL-terminated argument array
 *
 * @param start First token of command sequence
 * @return Newly allocated command structure, or NULL on allocation failure
 *
 * @note Uses track(ft_calloc() wrapper for memory allocation
 * @note Argument array is NULL-terminated for safe iteration
 * @note Caller must free returned structure with free_commands()
 * @see count_command_args(), track(ft_calloc(), free_commands()
 *
 * @code
 * t_token *tokens = tokenize("ls -la file.txt");
 * t_command *cmd = init_command(tokens);
 * @endcode
 */
t_command	*init_command(t_token *start)
{
	t_command	*cmd;
	int			arg_count;
	t_token		*current;

	current = start;
	cmd = track(ft_calloc(1, sizeof(t_command)));
	if (!cmd)
		return (NULL);
	arg_count = count_command_args(current);
	cmd->args = track(ft_calloc(arg_count + 1, sizeof(char *)));
	if (!cmd->args)
	{
		w_free(cmd);
		return (NULL);
	}
	cmd->args[arg_count] = NULL;
	cmd->redirects = NULL;
	cmd->next = NULL;
	return (cmd);
}

/**
 * @brief Appends command to end of command linked list
 * @details Traverses to list tail and links new command, or sets as head
 *          if list is empty
 *
 * @param cmd_list Double pointer to command list head
 * @param new_cmd Command to append to list
 * @return void
 *
 * @note Safe with NULL inputs (no-op)
 * @note Sets new command as head if list is empty
 * @note Maintains linked list integrity during insertion
 * @see init_command(), create_commandlst()
 */
void	add_command(t_command **cmd_list, t_command *new_cmd)
{
	t_command	*current;

	if (!cmd_list || !new_cmd)
		return ;
	if (!*cmd_list)
	{
		*cmd_list = new_cmd;
		return ;
	}
	current = *cmd_list;
	while (current->next)
		current = current->next;
	current->next = new_cmd;
}
