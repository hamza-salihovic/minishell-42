/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 15:01:52 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/02 12:07:11 by hasaliho         ###   ########.fr       */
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

void	free_redir(t_redir **redir)
{
	t_redir	*current;
	t_redir	*next_redir;

	if (!redir || !*redir)
		return ;
	current = *redir;
	while (current)
	{
		next_redir = current->next;
		if(current->filename)
			free(current->filename);
		free(current);
		current = next_redir;
	}
	*redir = NULL;
}

void	free_token(t_token **token)
{
	t_token	*current;
	t_token	*next_token;

	if (!token || !*token)
		return ;
	current = *token;
	while (current)
	{
		next_token = current->next;
		free(current->value);
		free(current);
		current = next_token;
	}
	*token = NULL;
}

void	free_string_array(char **array)
{
	int	i;

	if (!array)
		return ;
	i = 0;
	while (array[i])
	{
		free(array[i]);
		i++;
	}
	free(array);
	array = NULL;
}

void	free_commands(t_command **cmd)
{
	t_command	*current;
	t_command	*next_cmd;
	int		i;

	if (!cmd || !*cmd)
		return ;
	current = *cmd;
	while (current)
	{
		next_cmd = current->next;
		if(current->redirects)
			free_redir(&current->redirects);
		if(current->args)
			free_string_array(current->args);
		free(current);
		current = next_cmd;
	}
	cmd = NULL;
}
