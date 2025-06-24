/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_parser.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 14:49:43 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/24 12:16:46 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Processes redirection token and adds to command structure
 * @details Creates redirection node from current token, validates filename,
 *          and appends to command's redirection list
 *
 * @param current Double pointer to current token (advanced on success)
 * @param cmd Command structure to add redirection to
 * @return true on successful processing, false on allocation failure
 *
 * @note Frees command structure on redirection creation failure
 * @note Advances token pointer to filename token
 * @see create_redir(), add_redir()
 */
static bool	process_redirection(t_token **current, t_command *cmd)
{
	t_redir	*redir;

	redir = create_redir(current);
	if (!redir)
	{
		free_commands(cmd);
		return (false);
	}
	add_redir(&cmd->redirects, redir);
	*current = (*current)->next;
	return (true);
}

/**
 * @brief Processes word token as command argument
 * @details Duplicates token value into command's argument array at
 *          specified index, then advances token and index pointers
 *
 * @param current Double pointer to current token (advanced on success)
 * @param cmd Command structure to add argument to
 * @param i Pointer to argument index (incremented after assignment)
 * @return true on successful processing, false on allocation failure
 *
 * @note Frees command structure and prints error on malloc failure
 * @note Caller must ensure args array has sufficient capacity
 * @see ft_strdup(), free_commands()
 */
static bool	process_argument(t_token **current, t_command *cmd, int *i)
{
	cmd->args[*i] = track(ft_strdup((*current)->value));
	if (!cmd->args[(*i)++])
	{
		free_commands(cmd);
		ft_putstr_fd("Memory allocation error\n", STDERR_FILENO);
		return (false);
	}
	*current = (*current)->next;
	return (true);
}

/**
 * @brief Processes tokens until pipe token, handling arguments and redirections
 * @details Iterates through tokens processing redirections and arguments
 *          until encountering a pipe token or end of token list
 *
 * @param current Double pointer to current token (advanced during processing)
 * @param cmd Command structure to populate with arguments and redirections
 * @return true on successful processing, false on error
 *
 * @note Advances token pointer through processed tokens
 * @note Handles both redirection and argument tokens
 * @see process_redirection(), process_argument()
 */
static bool	process_tokens_until_pipe(t_token **current, t_command *cmd)
{
	int	i;

	i = 0;
	while (*current && (*current)->type != TOKEN_PIPE)
	{
		if (is_redirection((*current)->type))
		{
			if (!process_redirection(current, cmd))
				return (false);
		}
		else if (!process_argument(current, cmd, &i))
			return (false);
	}
	return (true);
}

/**
 * @brief Parses token sequence into single command structure
 * @details Validates syntax, processes arguments and redirections until
 *          pipe token or end of list, returning populated command
 *
 * @param tokens Double pointer to token list (advanced to next command)
 * @return Newly allocated command structure, or NULL on error
 *
 * @note Prints syntax error message and returns NULL on validation failure
 * @note Advances tokens pointer to pipe token or end of current command
 * @note Caller must free returned command structure
 * @see validate_syntax(), init_command(), process_redirection()
 *
 * @code
 * t_token *tokens = tokenize("ls -la > output.txt");
 * t_command *cmd = parse_command(&tokens);
 * @endcode
 */
t_command	*parse_command(t_token **tokens)
{
	t_command	*cmd;
	t_token		*current;

	current = *tokens;
	if (validate_syntax(tokens) == false)
		return (ft_putstr_fd("Syntax error\n", STDERR_FILENO),
			set_exit_status(2), NULL);
	if (!current)
		return (NULL);
	cmd = init_command(current);
	if (!cmd)
		return (NULL);
	if (!process_tokens_until_pipe(&current, cmd))
		return (NULL);
	*tokens = current;
	return (cmd);
}

/**
 * @brief Converts token list into linked list of command structures
 * @details Iteratively parses commands separated by pipes, building
 *          complete command pipeline from token sequence
 *
 * @param tokens Double pointer to token list head
 * @return Head of command linked list, or NULL on parsing error
 *
 * @note Frees entire command list on any parsing failure
 * @note Handles pipe-separated command sequences
 * @note Caller must free returned command list
 * @see parse_command(), add_command(), free_commands()
 *
 * @code
 * t_token *tokens = tokenize("ls | grep txt | wc -l");
 * t_command *pipeline = create_commandlst(&tokens);
 * @endcode
 */
t_command	*create_commandlst(t_token **tokens)
{
	t_command	*cmd_head;
	t_command	*cmd;
	t_token		*current_token;
	t_token		*token_copy;

	cmd_head = NULL;
	current_token = *tokens;
	while (current_token)
	{
		token_copy = current_token;
		cmd = parse_command(&token_copy);
		if (!cmd)
		{
			free_commands(cmd_head);
			return (NULL);
		}
		add_command(&cmd_head, cmd);
		if (token_copy && token_copy->type == TOKEN_PIPE)
			current_token = token_copy->next;
		else
			current_token = token_copy;
	}
	return (cmd_head);
}
