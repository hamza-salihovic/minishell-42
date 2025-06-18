/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 16:57:14 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/17 15:17:43 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

// Global variable for exit status
int	g_exit_status = 0;

int	main(int argc, char **argv, char **envp)
{
	char		*input;
	char		**env_copy;
	int			last_exit;
	t_command	*commands;

	(void)argc;
	(void)argv;
	input = NULL;
	commands = NULL;
	if (setup_environment(envp, &env_copy) != SUCCESS)
		exit (ERROR);
	while (1)
	{
		last_exit = read_input(&input);
		if (!input)
			break ;
		last_exit = parse_input(&input, &commands, (const char **)env_copy);
		// if some error (malloc fail, ...)
		//	break ;
		if (execute_commands(&last_exit, commands, &env_copy) != SUCCESS)
			break ;
	}
	exit_minishell(last_exit, &commands, &env_copy);
}
