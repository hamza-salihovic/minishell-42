/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 15:01:52 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/01 16:27:39 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

bool is_redirection(t_token_type type)
{
    return (type == TOKEN_REDIR_IN || type == TOKEN_REDIR_OUT ||
            type == TOKEN_REDIR_APPEND || type == TOKEN_REDIR_HEREDOC);
}

static int	count_command_args(t_token *start)
{
	int		count;
	t_token	*current;

	count = 0;
	current = start;
	while (current)
	{
		if (is_redirection(current->type))
		{
			if(!current->next || current->next->type != TOKEN_WORD)
				return (-1);
			current = current->next->next;
		}
		else if (current->type == TOKEN_WORD)
			count++;
		else if (current->type == TOKEN_PIPE)
			break ;
		else
			current = current->next;
		current = current->next;
	}
	return (count);
}

t_command	*create_command(t_token *start)
{
	t_command	*cmd;
	t_token		*current;
	int			i;
	int			arg_count;

	current = start;
	arg_count = count_command_args(current);
	cmd = ft_calloc(1, sizeof(t_command));
	if (!cmd)
		return (NULL);
	cmd->args = ft_calloc(arg_count + 1, sizeof(char *));
	if (!cmd->args)
	{
		free(cmd);
		return (NULL);
	}
	i = 0;
	while (current && current->type != TOKEN_PIPE)
	{
		if (is_redirection(current->type))
		{
			if (!current->next || current->next->type != TOKEN_WORD)
				break ;
			current = current->next->next;
		}
		else if (current->type == TOKEN_WORD)
			cmd->args[i++] = ft_strdup(current->value);
		current = current->next;
	}
	cmd->args[i] = NULL;
	cmd->redirects = NULL;
	cmd->next = NULL;
	return (cmd);
}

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

int		create_command_and_add(t_command **cmd_list, t_token **tokens)
{
	t_command	*new_cmd;
	t_token		*current;

	current = *tokens;
	while (current && current->type != TOKEN_PIPE)
		current = current->next;
	new_cmd = create_command(tokens);
	if (!new_cmd)
		return (-1);
	new_cmd->redirects = create_redirects(tokens);
	add_command(cmd_list, new_cmd);
	if (current)
	{
		*tokens = current->next;
	}
	return (0);
}
