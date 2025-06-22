/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_helpers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 11:28:40 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/22 13:01:33 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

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
	input = w_readline(SIG_MAIN);
	if (!input)
		return (SUCCESS);
	*input_ptr = input;
	if (g_exit_status == SIGINT + 128)
	{
		g_exit_status = 0;
		return (128 + SIGINT);
	}
	add_history(input);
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
	w_free(*in_ptr);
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
		return (ERROR);
	return (SUCCESS);
}

/**
 * @brief Performs cleanup and exits the minishell program gracefully.
 *
 * This function handles the complete shutdown sequence for the minishell
 * program, ensuring all allocated resources are properly freed before
 * termination. It clears the readline history, frees all memory tracked
 * by the internal memory management system, prints an exit message to
 * stderr, and terminates the program with the appropriate exit status.
 *
 * @param last_exit The intended exit status. This parameter is ignored
 *                  as the function uses g_exit_status instead for the
 *                  actual exit code.
 *
 * @note This function never returns as it calls exit() to terminate the
 *       program.
 * @note The actual exit status used is g_exit_status, not the last_exit
 *       parameter.
 * @note All readline history is cleared before exit.
 * @note All memory tracked by the internal memory management system is
 *       freed before exit.
 * @note An "exit" message is printed to stderr before termination.
 *
 * @see rl_clear_history()
 * @see ft_lstclear()
 * @see get_list_head()
 * @see exit()
 */
void	exit_minishell(int last_exit)
{
	rl_clear_history();
	ft_lstclear(get_list_head(), &free);
	ft_putendl_fd("exit", STDERR_FILENO);
	last_exit = g_exit_status;
	exit(last_exit);
}
