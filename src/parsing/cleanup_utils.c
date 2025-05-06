/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 10:38:26 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/06 10:40:51 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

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

void	free_commands(t_command *cmd)
{
	t_command	*current;
	t_command	*next_cmd;

	if (!cmd)
		return;
	
	current = cmd;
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
}