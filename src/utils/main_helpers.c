/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_helpers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 11:28:40 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/18 13:51:44 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Reads a line of input from the user with context-aware prompting.
 *
 * This function provides a wrapper around the readline library function,
 * configuring appropriate signal handlers and displaying context-specific
 * prompts based on whether the input is being read for normal shell
 * operation or heredoc processing. The function ensures proper signal
 * handling before attempting to read user input.
 *
 * @param heredoc A boolean flag indicating the input context. If true,
 *                configures the function for heredoc input processing
 *                with "here-document> " prompt and heredoc-specific signal
 *                handling. If false, configures for normal shell operation
 *                with "minishell> " prompt and standard signal handling.
 *
 * @return A pointer to a dynamically allocated string containing the user
 *         input line, or NULL if EOF is encountered (e.g., Ctrl+D) or if
 *         readline fails. The caller is responsible for freeing the
 *         returned string.
 *
 * @note This function calls set_signals() which may modify global signal
 *       handlers for SIGINT and SIGQUIT based on the heredoc parameter.
 * @note The returned string should be freed by the caller to prevent
 *       memory leaks.
 * @note Uses the readline library, which provides line editing capabilities
 *       and command history functionality.
 *
 * @see set_signals()
 * @see handle_main_sigint()
 * @see handle_heredoc_sigint()
 * @see readline(3)
 */
char	*w_readline(bool heredoc)
{
	char	*prompt;
	char	*input;

	set_signals(heredoc);
	if (heredoc)
		prompt = "here-document> ";
	else
		prompt = "minishell> ";
	input = readline((const char *)prompt);
	return (input);
}

/**
 * @brief Reads user input and handles signal interruptions appropriately.
 *
 * This function manages the complete input reading process for the shell,
 * including proper handling of signal interruptions (particularly SIGINT).
 * It delegates the actual input reading to w_readline() and processes the
 * result, adding valid input to the command history and handling edge cases
 * such as EOF and signal interruptions.
 *
 * @param input_ptr A pointer to a char pointer where the read input will be
 *                  stored. The function will allocate memory for the input
 *                  and assign it to *input_ptr. Must not be NULL.
 *
 * @return SUCCESS (0) if input was successfully read and stored, or if EOF
 *         was encountered. Returns (128 + SIGINT) if the input was
 *         interrupted by SIGINT signal. Returns ERROR if input_ptr is NULL.
 *
 * @note The caller is responsible for freeing the memory allocated for
 *       *input_ptr when it contains valid input.
 * @note This function modifies the global variable g_exit_status when
 *       handling SIGINT interruptions.
 * @note Valid input (non-NULL, non-empty) is automatically added to the
 *       readline history for user convenience.
 *
 * @see w_readline()
 * @see add_history()
 */
int	read_input(char **input_ptr)
{
	char	*input;

	if (!input_ptr)
		return (ERROR);
	input = w_readline(false);
	if (!input)
		return (SUCCESS);
	if (g_exit_status == SIGINT)
	{
		g_exit_status = 0;
		return (128 + SIGINT);
	}
	add_history(input);
	*input_ptr = input;
	return (SUCCESS);
}

/**
 * @brief Parses raw input string into executable command structures.
 *
 * This function orchestrates the complete parsing pipeline, transforming
 * raw user input into a structured command list ready for execution. The
 * process includes tokenization, command list creation, memory cleanup of
 * intermediate structures, and variable expansion. The function ensures
 * proper memory management throughout the parsing process.
 *
 * @param in_ptr A pointer to a char pointer containing the raw input string
 *               to be parsed. The input string will be freed and the
 *               pointer set to NULL after tokenization. Must not be NULL
 *               and *in_ptr must not be NULL.
 * @param cmds_ptr A pointer to a t_command pointer where the resulting
 *                 command list will be stored. Any existing commands will
 *                 be freed before assignment. Must not be NULL.
 * @param env_copy A pointer to an array of environment variable strings
 *                 used during the expansion process. Used for variable
 *                 substitution and expansion operations.
 *
 * @return SUCCESS (0) if parsing completed successfully, ERROR if any of
 *         the required parameters are NULL or invalid.
 *
 * @note The input string (*in_ptr) is freed and set to NULL during this
 *       function, regardless of success or failure.
 * @note Any existing commands in *cmds_ptr are freed before new commands
 *       are assigned.
 * @note All intermediate token structures are properly cleaned up before
 *       function return.
 *
 * @see parse_input_to_tokens()
 * @see create_commandlst()
 * @see expander_loop()
 * @see free_commands()
 * @see free_token_list()
 */
int	parse_input(char **in_ptr, t_command **cmds_ptr, const char **env_copy)
{
	t_token	*token;

	if (!in_ptr || !*in_ptr || !cmds_ptr)
		return (ERROR);
	token = NULL;
	token = parse_input_to_tokens(*in_ptr);
	free(*in_ptr);
	*in_ptr = NULL;
	free_commands(*cmds_ptr);
	*cmds_ptr = create_commandlst(&token);
	free_token_list(&token);
	expander_loop(*cmds_ptr, env_copy);
	return (SUCCESS);
}

/**
 * @brief Executes a list of parsed commands and manages exit status.
 *
 * This function serves as the main execution coordinator, delegating to
 * the core execute() function while managing exit status tracking and
 * handling special cases such as single exit commands. It updates both
 * the local exit status and the global exit status variable, ensuring
 * consistent state management throughout command execution.
 *
 * @param last_exit A pointer to an integer where the exit status of the
 *                  last executed command will be stored. Must not be NULL.
 *                  Will be set to ERROR if validation fails.
 * @param cmds A pointer to the command list to be executed. Can be NULL
 *             if no commands need execution.
 * @param env_ptr A pointer to a pointer to the environment variable array.
 *                The environment may be modified during command execution.
 *                Must not be NULL.
 *
 * @return The exit status of the executed command(s) if a single exit
 *         command was executed, otherwise returns SUCCESS (0). Returns
 *         the error status if parameter validation fails.
 *
 * @note This function modifies the global variable g_exit_status to
 *       reflect the execution results.
 * @note Special handling is provided for single exit commands, which
 *       return their specific exit status rather than SUCCESS.
 * @note The environment array (*env_ptr) may be modified during execution.
 *
 * @see execute()
 * @see single_exit_command()
 */
int	execute_commands(int *last_exit, t_command *cmds, char ***env_ptr)
{
	if (!last_exit || !env_ptr)
	{
		*last_exit = ERROR;
		g_exit_status = *last_exit;
		return (*last_exit);
	}
	*last_exit = execute(*last_exit, cmds, env_ptr);
	g_exit_status = *last_exit;
	if (single_exit_command(cmds))
		return (*last_exit);
	return (SUCCESS);
}

/**
 * @brief Performs clean shutdown of the minishell program.
 *
 * This function handles the complete cleanup and termination sequence for
 * the minishell program. It ensures all allocated memory is properly
 * freed, command history is cleared, and the program exits with the
 * appropriate status code. The function performs comprehensive cleanup
 * of all major data structures before program termination.
 *
 * @param last_exit The exit status from the last executed command. This
 *                  parameter is overridden by g_exit_status before exit.
 * @param cmds_ptr A pointer to a pointer to the command list structure.
 *                 If not NULL, the commands will be freed. Can be NULL
 *                 if no commands need cleanup.
 * @param env_ptr A pointer to a pointer to the environment variable array.
 *                If not NULL, the environment array will be freed. Can be
 *                NULL if no environment cleanup is needed.
 *
 * @note This function never returns as it calls exit() to terminate the
 *       program.
 * @note The function prints "exit" to stderr before termination to
 *       indicate clean shutdown.
 * @note All readline history is cleared before exit to prevent memory
 *       leaks.
 * @note The actual exit status used is g_exit_status, not the last_exit
 *       parameter.
 *
 * @see rl_clear_history()
 * @see free_commands()
 * @see free_pointer_array()
 * @see exit(3)
 */
void	exit_minishell(int last_exit, t_command **cmds_ptr, char ***env_ptr)
{
	rl_clear_history();
	if (cmds_ptr)
		free_commands(*cmds_ptr);
	if (env_ptr)
		free_pointer_array((void **)(*env_ptr));
	ft_putendl_fd("exit", STDERR_FILENO);
	last_exit = g_exit_status;
	exit(last_exit);
}
