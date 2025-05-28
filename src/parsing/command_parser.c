/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_parser.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 14:49:43 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/14 13:33:37 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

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

static bool	process_argument(t_token **current, t_command *cmd, int *i)
{
	cmd->args[*i] = ft_strdup((*current)->value);
	if (!cmd->args[(*i)++])
	{
		free_commands(cmd);
		ft_putstr_fd("Memory allocation error\n", STDERR_FILENO);
		return (false);
	}
	*current = (*current)->next;
	return (true);
}

t_command	*parse_command(t_token **tokens)
{
	t_command	*cmd;
	t_token		*current;
	int			i;

	current = *tokens;
	if (validate_syntax(tokens) == false)
		return (ft_putstr_fd("Syntax error\n", STDERR_FILENO), NULL);
	if (!current)
		return (NULL);
	cmd = init_command(current);
	if (!cmd)
		return (NULL);
	i = 0;
	while (current && current->type != TOKEN_PIPE)
	{
		if (is_redirection(current->type))
		{
			if (!process_redirection(&current, cmd))
				return (NULL);
		}
		else if (!process_argument(&current, cmd, &i))
			return (NULL);
	}
	*tokens = current;
	return (cmd);
}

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
