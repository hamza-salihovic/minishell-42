/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 10:57:25 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/29 09:24:49 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Coordinates variable resolution and string fusion for expansion
 * @details Orchestrates the complete variable expansion process by first
 *          attempting special variable resolution, then environment variable
 *          lookup, and finally performing string fusion with cleanup handling.
 *
 * @param str Original string containing variable placeholder (ownership
 *            transferred)
 * @param placeholder Variable name to resolve (ownership transferred)
 * @param env NULL-terminated environment strings array for variable lookup
 * @return Newly allocated string with variable expanded, or NULL on failure
 *
 * @note All input parameters are freed automatically by this function
 * @note Uses resolve_special_variable() for special vars like '$?'
 * @note Falls back to resolve_env_variable() for environment lookup
 * @note Depends on perform_fusion() for string replacement
 * @see expand() for recursive expansion context
 *
 * @code
 * char *result = update_expanded_str(str, placeholder, env);
 * // str and placeholder are freed automatically
 * @endcode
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
 * free(expanded);
 * @endcode
 */
char	*expand(char *current_str, const char **env)
{
	char	*var_name;
	int		i;

	i = 0;
	if (!current_str || !is_dollar(current_str))
		return (current_str);
	while (current_str[i] && current_str[i] != '$')
	{
		i++;
	}
	if (current_str[i] == '\0' || current_str[i + 1] == '\0')
		return (current_str);
	i++;
	var_name = parse_var_name(current_str + i);
	if (!var_name)
	{
		return (current_str);
	}
	current_str = update_expanded_str(current_str, var_name, env);
	return (expand(current_str, env));
}

/**
 * @brief Validates redirection eligibility for variable expansion
 * @details Determines if a redirection structure contains expandable content
 *          by checking redirection type and filename presence. Heredoc
 *          redirections are excluded from expansion.
 *
 * @param curr_re Pointer to redirection structure to validate
 * @return 1 if expansion eligible, 0 if not expandable or NULL input
 *
 * @note Heredoc redirections (TOKEN_REDIR_HEREDOC) are never expanded
 * @note Requires non-NULL filename containing '$' characters
 * @note Uses is_dollar() for '$' detection with quote awareness
 * @see expander_loop() for usage in redirection processing
 *
 * @code
 * if (is_re_valid_for_expansion(redir))
 *     redir->filename = expand(redir->filename, env);
 * @endcode
 */
static int	is_re_valid_for_expansion(t_redir *curr_re)
{
	return ((curr_re->type != TOKEN_REDIR_HEREDOC && curr_re->filename
			&& is_dollar(curr_re->filename)));
}

/**
 * @brief Processes all commands for variable expansion and quote removal
 * @details Iterates through command list performing variable expansion on
 *          arguments and redirection filenames, followed by quote removal.
 *          Handles different redirection types with appropriate expansion
 *          rules.
 *
 * @param commands Pointer to first command in linked list structure
 * @param env NULL-terminated environment strings array for variable lookup
 * @return void
 *
 * @note Modifies command structures in-place with expanded content
 * @note Heredoc redirections skip quote removal to preserve literal content
 * @note Uses expand() for variable processing and remove_quotes() for
 *       cleanup
 * @note Safe with NULL commands input (no-op)
 * @see is_re_valid_for_expansion() for redirection filtering
 *
 * @code
 * expander_loop(command_list, environment);
 * // All variables expanded and quotes removed in command_list
 * @endcode
 */
void	expander_loop(t_command *commands, const char **env)
{
	t_redir		*curr_re;
	t_command	*curr;
	int			i;

	curr = commands;
	while (curr)
	{
		i = 0;
		curr_re = curr->redirects;
		while (curr->args && curr->args[i])
		{
			if (is_dollar(curr->args[i]))
				curr->args[i] = expand(curr->args[i], env);
			remove_quotes(&curr->args[i++]);
		}
		while (curr_re)
		{
			if (is_re_valid_for_expansion(curr_re))
				curr_re->filename = expand(curr_re->filename, env);
			if (curr_re->type != TOKEN_REDIR_HEREDOC)
				remove_quotes(&curr_re->filename);
			curr_re = curr_re->next;
		}
		curr = curr->next;
	}
}
