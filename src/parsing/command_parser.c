/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_parser.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 14:49:43 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/01 16:22:04 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

// Main parsing function example
t_command *parse_command(t_token **tokens)
{
	t_redir *redir;
	t_command *cmd = init_command();
	t_token **current = tokens;

	while (*current)
	{
		if (is_redirection((*current)->type))
		{
			redir = create_redir(*current);
			if (!redir)
			{
				free_command(cmd);
				return NULL;
			}
			add_redir(&cmd->redirects, redir);
			*current = (*current)->next;
			if (*current)
				*current = (*current)->next;
		}
		else
		{
			add_arg_to_command(cmd, (*current)->value);
			*current = (*current)->next;
		}
	}
	return cmd;
}

