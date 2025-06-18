/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 19:16:33 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/10 20:35:29 by vpoka            ###   ########.fr       */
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
void	handle_main_sigint(int signum)
{
	(void)signum;
	ft_putstr_fd("\n", STDOUT_FILENO);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
	g_exit_status = SIGINT;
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
void	handle_heredoc_sigint(int signum)
{
	(void)signum;
	if (ioctl(STDIN_FILENO, TIOCSTI, "\n") == -1)
		custom_perror("heredoc", "ioctl", 0);
	rl_on_new_line();
	g_exit_status = SIGINT;
}

/**
 * @brief Configures signal handlers for the minishell process.
 *
 * This function sets up signal handling for SIGINT and SIGQUIT based on
 * the current context (main shell or heredoc processing). It uses the
 * sigaction system call to install appropriate signal handlers. SIGINT
 * behavior varies depending on context, while SIGQUIT is always ignored
 * to prevent the shell from terminating unexpectedly.
 *
 * @param heredoc A boolean flag indicating the current context. If true,
 *                configures signals for heredoc processing; if false,
 *                configures signals for the main shell prompt.
 *
 * @return SUCCESS (0) if signal configuration is successful, ERROR (1)
 *         if any sigaction call fails.
 *
 * @note SIGQUIT is always set to SIG_IGN (ignored) regardless of context.
 * @note This function must be called whenever the context changes between
 *       main shell and heredoc processing.
 * @see handle_main_sigint()
 * @see handle_heredoc_sigint()
 */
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
