/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_parser.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 14:49:43 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/02 17:26:14 by hasaliho         ###   ########.fr       */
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
	if(validate_syntax(tokens) == false)
	{
		ft_putstr_fd("Syntax error\n", STDERR_FILENO);
		return (NULL);
	}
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
			redir = create_redir(&current);
			if (!redir)
			{
				free_commands(cmd);  // Changed from &cmd to cmd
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
				free_commands(cmd);  // Changed from &cmd to cmd
				ft_putstr_fd("Memory allocation error\n", STDERR_FILENO);
				return (NULL);
			}
			current = current->next;
		}
	}
	*tokens = current;
	return (cmd);
}

t_command *commandlst(t_token **tokens)
{
    t_command *cmd_head = NULL;
    t_command *cmd;
    t_token *current_token;

    current_token = *tokens;
    
    while (current_token)
    {
        t_token *token_copy = current_token;
        cmd = parse_command(&token_copy);
        if (!cmd)
        {
            free_commands(cmd_head);
            return (NULL);
        }
        add_command(&cmd_head, cmd);
        // Move to the next pipe token if there is one
        if (token_copy && token_copy->type == TOKEN_PIPE)
            current_token = token_copy->next;
        else
            current_token = token_copy;
    }
    return (cmd_head);
}

