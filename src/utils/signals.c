/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 19:16:33 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/22 12:57:41 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Handles SIGINT signal for the main shell prompt.
 *
 * This function is called when SIGINT (Ctrl+C) is received during the
 * main shell prompt. It provides a clean way to interrupt the current
 * input line without terminating the shell process. The function clears
 * the current input line, moves to a new line, and updates the global
 * exit status to reflect the signal interruption.
 *
 * @param signum The signal number received (expected to be SIGINT).
 *               This parameter is explicitly unused in the function.
 *
 * @note This function modifies the global variable g_exit_status.
 * @note Uses readline library functions to maintain prompt state.
 * @see handle_heredoc_sigint()
 * @see set_signals()
 */
static void	handle_main_sigint(int signum)
{
	(void)signum;
	ft_putstr_fd("\n", STDOUT_FILENO);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
	g_exit_status = SIGINT + 128;
}

/**
 * @brief Handles SIGINT signal during heredoc input processing.
 *
 * This function is called when SIGINT (Ctrl+C) is received while the
 * shell is processing heredoc input. It uses a different approach than
 * the main prompt handler, utilizing ioctl with TIOCSTI to inject a
 * newline character into the terminal input stream, effectively
 * terminating the heredoc input loop gracefully.
 *
 * @param signum The signal number received (expected to be SIGINT).
 *               This parameter is explicitly unused in the function.
 *
 * @note This function modifies the global variable g_exit_status.
 * @note Uses ioctl system call which may fail and trigger an error.
 * @warning The ioctl call may fail on some systems or terminals.
 * @see handle_main_sigint()
 * @see set_signals()
 */
static void	handle_heredoc_sigint(int signum)
{
	(void)signum;
	if (ioctl(STDIN_FILENO, TIOCSTI, "\n") == -1)
		custom_perror("heredoc", "ioctl");
	rl_on_new_line();
	g_exit_status = SIGINT + 128;
}

// docs
static int	set_sigint(int sig_type)
{
	struct sigaction	sigint;

	if (sig_type == SIG_MAIN)
		sigint.sa_handler = handle_main_sigint;
	else if (sig_type == SIG_HEREDOC)
		sigint.sa_handler = handle_heredoc_sigint;
	else
		sigint.sa_handler = SIG_DFL;
	sigemptyset(&sigint.sa_mask);
	sigint.sa_flags = 0;
	if (sigaction(SIGINT, &sigint, NULL) == -1)
	{
		custom_perror("signals", "");
		return (ERROR);
	}
	return (SUCCESS);
}

// docs
static int	set_sigquit(int sig_type)
{
	struct sigaction	sigquit;

	if (sig_type != SIG_DEFAULT)
		sigquit.sa_handler = SIG_IGN;
	else
		sigquit.sa_handler = SIG_DFL;
	sigemptyset(&sigquit.sa_mask);
	sigquit.sa_flags = 0;
	if (sigaction(SIGQUIT, &sigquit, NULL) == -1)
	{
		custom_perror("signals", "");
		return (ERROR);
	}
	return (SUCCESS);
}

// docs
int	set_signals(int sig_type)
{
	if (set_sigint(sig_type) != SUCCESS)
		return (ERROR);
	if (set_sigquit(sig_type) != SUCCESS)
		return (ERROR);
	return (SUCCESS);
}
