/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 19:16:33 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/02 21:40:32 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	handle_main_sigint(int signum)
{
	(void)signum;
	ft_putstr_fd("\n", STDOUT_FILENO);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
	g_exit_status = 128 + SIGINT;
}

void	handle_heredoc_sigint(int signum)
{
	(void)signum;
	ft_putstr_fd("\n", STDOUT_FILENO);
	rl_replace_line("", 0);
	rl_done = 1;
	g_exit_status = 128 + SIGINT;
}

int	set_signals(bool heredoc)
{
	struct sigaction	sigint;
	struct sigaction	sigquit;

	if (heredoc)
		sigint.sa_handler = handle_heredoc_sigint;
	else
		sigint.sa_handler = handle_main_sigint;
	sigemptyset(&sigint.sa_mask);
	sigint.sa_flags = 0;
	if (sigaction(SIGINT, &sigint, NULL) == -1)
	{
		custom_perror("signals", "", 0);
		return (ERROR);
	}
	sigquit.sa_handler = SIG_IGN;
	sigemptyset(&sigquit.sa_mask);
	sigquit.sa_flags = 0;
	if (sigaction(SIGQUIT, &sigquit, NULL) == -1)
	{
		custom_perror("signals", "", 0);
		return (ERROR);
	}
	return (SUCCESS);
}
