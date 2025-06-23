/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 19:16:33 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/23 15:11:17 by vpoka            ###   ########.fr       */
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
	g_exit_status = FATAL_ERROR + SIGINT;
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
	g_exit_status = FATAL_ERROR + SIGINT;
}

/**
 * @brief Sets up SIGINT signal handling based on the specified type.
 *
 * This function configures the SIGINT signal handler according to the
 * provided signal type. It can set up different handlers for main shell
 * operation, heredoc processing, or restore default signal behavior.
 * The function uses sigaction to register the appropriate handler and
 * initializes the signal mask and flags.
 *
 * @param sig_type The type of signal handling to configure. Valid values
 *                 are SIG_MAIN for main shell prompt handling, SIG_HEREDOC
 *                 for heredoc input handling, or any other value for
 *                 default signal behavior.
 *
 * @return Returns SUCCESS (0) on successful signal setup, ERROR (-1) if
 *         the sigaction system call fails.
 *
 * @note This function clears the signal mask and sets no special flags.
 * @see handle_main_sigint()
 * @see handle_heredoc_sigint()
 * @see set_signals()
 */
static int	set_sigint(int sig_type)
{
	struct sigaction	sigint;

	if (sig_type == SIG_MAIN)
		sigint.sa_handler = handle_main_sigint;
	else if (sig_type == SIG_HEREDOC)
		sigint.sa_handler = handle_heredoc_sigint;
	else if (sig_type == SIG_IGNORE)
		sigint.sa_handler = SIG_IGN;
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

/**
 * @brief Sets up SIGQUIT signal handling based on the specified type.
 *
 * This function configures the SIGQUIT signal handler according to the
 * provided signal type. For non-default signal types, it ignores SIGQUIT
 * signals to prevent the shell from being terminated by Ctrl+\. For
 * default signal type, it restores the default SIGQUIT behavior.
 *
 * @param sig_type The type of signal handling to configure. If not equal
 *                 to SIG_DEFAULT, SIGQUIT will be ignored. If equal to
 *                 SIG_DEFAULT, default SIGQUIT behavior is restored.
 *
 * @return Returns SUCCESS (0) on successful signal setup, ERROR (-1) if
 *         the sigaction system call fails.
 *
 * @note This function clears the signal mask and sets no special flags.
 * @see set_signals()
 * @see set_sigint()
 */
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

/**
 * @brief Configures both SIGINT and SIGQUIT signal handlers.
 *
 * This function serves as the main entry point for signal configuration
 * in the minishell. It sets up both SIGINT and SIGQUIT signal handlers
 * according to the specified signal type. The function ensures that both
 * signals are properly configured or reports an error if either setup
 * fails.
 *
 * @param sig_type The type of signal handling to configure. This value
 *                 is passed to both set_sigint and set_sigquit functions
 *                 to determine the appropriate signal behavior.
 *
 * @return Returns SUCCESS (0) if both signal setups succeed, ERROR (-1)
 *         if either SIGINT or SIGQUIT setup fails.
 *
 * @note This function must be called to properly initialize signal
 *       handling before shell operation begins.
 * @see set_sigint()
 * @see set_sigquit()
 */
int	set_signals(int sig_type)
{
	if (set_sigint(sig_type) != SUCCESS)
		return (ERROR);
	if (set_sigquit(sig_type) != SUCCESS)
		return (ERROR);
	return (SUCCESS);
}
