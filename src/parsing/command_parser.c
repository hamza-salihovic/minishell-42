/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_parser.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 14:49:43 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/02 12:19:08 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

// Main parsing function example
t_command *parse_command(t_token **tokens)
{
	t_redir		*redir;
	t_command	*cmd;
	t_token		*current;
	int i;
	
	current = *tokens;
	if (!current)
		return NULL;
	cmd = init_command(current);
	if (!cmd)
	{
		ft_putstr_fd("Memory allocation error\n", STDERR_FILENO);
		return NULL;
	}
	i = 0;
	while (current && current->type != TOKEN_PIPE)
	{
		if (is_redirection(current->type))
		{
			redir = create_redir(current);
			if (!redir)
			{
				free_commands(&cmd);
				return (NULL);
			}
			add_redir(&cmd->redirects, redir);
			current = current->next;
		}
		else
		{
			cmd->args[i] = ft_strdup(current->value);
			if (!cmd->args[i++])
			{
				free_commands(&cmd);
				ft_putstr_fd("Memory allocation error\n", STDERR_FILENO);
				return (NULL);
			}
			current = current->next;
		}
	}
	*tokens = current;
	return (cmd);
}

t_command **commandlst(t_token **tokens)
{
	t_command	**cmd_list;
	t_command	*cmd;
	int			i;

	cmd_list = NULL;
	while (*tokens)
	{
		cmd = parse_command(tokens);
		if (!cmd)
		{
			free_commands(cmd_list);
			return (NULL);
		}
		add_command(cmd_list, cmd);
	}
	return (cmd_list);
}

