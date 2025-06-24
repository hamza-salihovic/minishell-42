/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 16:57:14 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/24 07:52:51 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	g_signal = 0;

int	main(int argc, char **argv, char **envp)
{
	char		*input;
	char		**env_copy;
	t_command	*commands;

	(void)argc;
	(void)argv;
	input = NULL;
	commands = NULL;
	set_exit_status(0);
	if (setup_environment(envp, &env_copy) != SUCCESS)
		exit (ERROR);
	while (1)
	{
		read_input(&input);
		if (!input)
			break ;
		if (parse_input(&input, &commands, (const char **)env_copy) == SUCCESS)
			if (execute_commands(commands, &env_copy) != SUCCESS)
				break ;
	}
	exit_minishell();
}
