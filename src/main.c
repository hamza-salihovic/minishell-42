/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 16:57:14 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/07 11:19:33 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

// Global variable for exit status
int			g_exit_status = 0;

static void	setup_signal_handlers(void)
{
	// TODO: Implement signal handling
}

static void	cleanup_shell(void)
{
	// TODO: Implement cleanup (free memory, reset signals, etc.)
}

int	main(int argc, char **argv, char **envp)
{
	char	*input;
	static int	newest_exit = 0;

	(void)argc;
	(void)argv;
	(void)envp;
	setup_signal_handlers();
	while (1)
	{
		input = readline("minishell> ");
		if (!input)
		{
			printf("\nexit\n");
			break ;
		}
		if (*input)
		{
			add_history(input);
			// TODO: Parse input
			// TODO: Execute commands
		}
		free(input);
	}
	cleanup_shell();
	return (g_exit_status);
}
