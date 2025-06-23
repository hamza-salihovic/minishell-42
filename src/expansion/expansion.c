/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 10:57:25 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/22 11:55:14 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Updates string by expanding a single variable
 * @param str String containing variable to expand (ownership transferred)
 * @param placeholder Variable name to expand (ownership transferred)
 * @param env Environment variables array
 * @return Newly allocated string with variable expanded, or NULL on failure
 *
 * @note All input parameters are freed automatically by this function
 */
static char	*update_expanded_str(char *str, char *placeholder, const char **env)
{
	char	*expanded_str;

	expanded_str = resolve_special_variable(placeholder);
	if (!expanded_str)
		expanded_str = resolve_env_variable(placeholder, env);
	if (!expanded_str)
		return (cleanup_expansion_and_str_return(str, placeholder, NULL));
	return (perform_fusion(str, placeholder, expanded_str));
}

/**
 * @brief Recursively expands all variables in string with quote awareness
 * @details Processes strings containing variable placeholders by locating
 *          '$' symbols, extracting variable names, and performing recursive
 *          expansion until no more variables remain. Handles quote context
 *          through is_dollar() validation.
 *
 * @param current_str Input string to process (must be null-terminated)
 * @param env NULL-terminated environment strings array for variable lookup
 * @return Newly allocated string with all variables expanded, or original
 *         string if no expansion needed
 *
 * @note Caller must free returned string if different from input
 * @note Original string ownership transfers to function on expansion
 * @note Uses recursive approach for nested variable expansion
 * @note Depends on parse_var_name() for variable name extraction
 * @see update_expanded_str() for individual variable processing
 *
 * @code
 * char *expanded = expand(ft_strdup("$HOME/bin"), env);
 * // Returns "/home/user/bin" (if HOME=/home/user)
 * w_free(expanded);
 * @endcode
 */
char	*expand(char *current_str, const char **env)
{
	static int	limit = 0;
	char		*var_name;
	char		*pos_of_dollar;

	pos_of_dollar = current_str;
	if (!current_str || !is_dollar(current_str) || limit >= 40)
	{
		limit = 0;
		return (current_str);
	}
	go_to_valid_dollar_pos(&pos_of_dollar);
	if (!pos_of_dollar || pos_of_dollar[0] == '\0')
	{
		limit = 0;
		return (current_str);
	}
	var_name = parse_var_name(pos_of_dollar);
	if (!var_name)
	{
		limit = 0;
		return (current_str);
	}
	current_str = update_expanded_str(current_str, var_name, env);
	limit++;
	return (expand(current_str, env));
}

/**
 * @brief Processes all commands for variable expansion with error checking
 * @details Iterates through command list performing variable expansion on
 *          arguments and redirection filenames, followed by quote removal.
 *          Returns error status if any expansion fails.
 *
 * @param commands Pointer to first command in linked list structure
 * @param env NULL-terminated environment strings array for variable lookup
 * @return SUCCESS (0) on success, ERROR (1) on failure 
 * (e.g., ambiguous redirect)
 *
 * @note Stops processing on first error encountered
 * @note Use this version when you need to detect expansion errors
 */
int	expander_loop(t_command *commands, const char **env)
{
	t_command	*curr;

	curr = commands;
	while (curr)
	{
		if (process_command_args(&curr, env) == ERROR)
			return (ERROR);
		if (process_command_redirections(curr, env) == ERROR)
			return (ERROR);
		curr = curr->next;
	}
	return (SUCCESS);
}
