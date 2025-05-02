/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 15:01:52 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/02 16:18:59 by hasaliho         ###   ########.fr       */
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

int		create_command_and_add(t_command **cmd_list, t_token **tokens)
{
	t_command	*new_cmd;
	t_token		*current;

	current = *tokens;
	while (current && current->type != TOKEN_PIPE)
		current = current->next;
	new_cmd = create_command(*tokens);
	if (!new_cmd)
		return (-1);
	new_cmd->redirects = create_redir(*tokens);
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

// Removed duplicate definition of free_token to resolve multiple definition conflict.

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
	//array = NULL;
}

void	backup_free_commands(t_command **cmd)
{
	int i;

	if (!cmd)
		return;
	
	i = 0;
	while (cmd[i])
	{
		if(cmd[i]->redirects)
			free_redir(&cmd[i]->redirects);
		if(cmd[i]->args)
			free_string_array(cmd[i]->args);
		free(cmd[i]);
		i++;
	}
	free(cmd);
}

void	free_commands(t_command *cmd)
{
	t_command	*current;
	t_command	*next_cmd;

	if (!cmd)
	{
		printf("DEBUG: free_commands called with NULL pointer\n");
		return;
	}
	
	printf("DEBUG: Starting to free command list\n");
	current = cmd;
	while (current)
	{
		printf("DEBUG: Freeing command at %p\n", (void*)current);
		next_cmd = current->next;
		
		if(current->redirects)
		{
			printf("DEBUG: - Freeing redirects at %p\n", (void*)current->redirects);
			free_redir(&current->redirects);
		}
		
		if(current->args)
		{
			printf("DEBUG: - Freeing args array at %p\n", (void*)current->args);
			int j = 0;
			while (current->args[j])
			{
				printf("DEBUG:   - Freeing arg[%d]: '%s' at %p\n", j, current->args[j], (void*)current->args[j]);
				j++;
			}
			free_string_array(current->args);
		}
		
		printf("DEBUG: - Now freeing command struct\n");
		free(current);
		current = next_cmd;
	}
	
	printf("DEBUG: free_commands completed\n");
}

void	free_commands_and_debug_print(t_command **cmd)
{
	int i;

	if (!cmd)
	{
		printf("DEBUG: free_commands called with NULL pointer\n");
		return;
	}
	
	printf("DEBUG: Starting to free command array at %p\n", (void*)cmd);
	i = 0;
	while (cmd[i])
	{
		printf("DEBUG: Freeing command[%d] at %p\n", i, (void*)cmd[i]);
		
		if(cmd[i]->redirects)
		{
			printf("DEBUG: - Freeing redirects at %p\n", (void*)cmd[i]->redirects);
			free_redir(&cmd[i]->redirects);
		}
		
		if(cmd[i]->args)
		{
			printf("DEBUG: - Freeing args array at %p\n", (void*)cmd[i]->args);
			int j = 0;
			while (cmd[i]->args[j])
			{
				printf("DEBUG:   - Freeing arg[%d]: '%s' at %p\n", j, cmd[i]->args[j], (void*)cmd[i]->args[j]);
				j++;
			}
			free_string_array(cmd[i]->args);
		}
		
		printf("DEBUG: - Finished freeing command[%d], now freeing command struct\n", i);
		free(cmd[i]);
		i++;
	}
	
	printf("DEBUG: Freeing command array itself at %p\n", (void*)cmd);
	free(cmd);
	printf("DEBUG: free_commands completed\n");
}
