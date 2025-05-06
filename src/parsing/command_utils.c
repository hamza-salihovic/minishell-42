/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 15:01:52 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/06 10:42:45 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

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
			if(!current->next || current->next->type != TOKEN_WORD)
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
t_command	*init_command(t_token *start)
{
	t_command	*cmd;
	int			arg_count;
	t_token		*current;

	current = start;
	cmd = ft_calloc(1, sizeof(t_command));
	if (!cmd)
		return (NULL);
	arg_count = count_command_args(current);
	cmd->args = ft_calloc(arg_count + 1, sizeof(char *));
	if (!cmd->args)
	{
		free(cmd);
		return (NULL);
	}
	cmd->args[arg_count] = NULL;
	cmd->redirects = NULL;
	cmd->next = NULL;
	return (cmd);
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
