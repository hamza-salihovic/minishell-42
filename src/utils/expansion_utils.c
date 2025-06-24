/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 14:12:18 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/24 17:02:37 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Detects expandable dollar signs in string based on quote context
 * @details Scans string for '$' characters that are eligible for variable
 *          expansion. Single quotes prevent expansion while double quotes
 *          allow it. Properly handles nested quotes.
 *
 * @param str Input string to analyze (must be null-terminated)
 * @return 1 if expandable '$' found, 0 if no expansion needed or NULL input
 *
 * @note Single-quoted sections disable expansion entirely
 * @note Double-quoted sections preserve expansion capability
 * @note Single quotes inside double quotes are treated as literal characters
 * @see expand() for expansion logic implementation
 *
 * @code
 * is_dollar("$HOME");              // Returns 1
 * is_dollar("'$HOME'");            // Returns 0 (single quoted)
 * is_dollar("\"$HOME\"");          // Returns 1 (double quoted)
 * is_dollar("\"This is '$USER'\"");
 * // Returns 1 (single quotes inside double quotes)
 * @endcode
 */
int	is_dollar(char *str)
{
	bool	is_single_quoted;
	bool	is_double_quoted;

	if (!str)
		return (0);
	is_single_quoted = false;
	is_double_quoted = false;
	while (*str)
	{
		if (*str == '\'' && !is_double_quoted)
		{
			is_single_quoted = !is_single_quoted;
		}
		else if (*str == '"' && !is_single_quoted)
		{
			is_double_quoted = !is_double_quoted;
		}
		else if (*str == '$' && !is_single_quoted)
		{
			return (1);
		}
		str++;
	}
	return (0);
}

/**
 * @brief Extracts valid variable name from input string following shell
 *        naming rules
 * @details Parses variable names according to POSIX shell conventions.
 *          Handles special variables like '$?' and validates identifier
 *          character sets.
 *
 * @param input String starting at potential variable name (must be
 *              null-terminated)
 * @return Newly allocated string containing variable name, or NULL if invalid
 *
 * @note Caller must free returned string
 * @note Special variable '$?' returns "?" string
 * @note Regular variables must start with letter or underscore
 * @note Depends on is_valid_variable_char() for character validation
 * @see expand() for variable name extraction context
 *
 * @code
 * char *name = parse_var_name("HOME/path");  // Returns "HOME"
 * char *special = parse_var_name("?");       // Returns "?"
 * w_free(name); w_free(special);
 * @endcode
 */
char	*parse_var_name(char *input)
{
	int		length;
	char	*var_name;

	if (!input)
		return (NULL);
	if (*input == '?')
		return (track(ft_strdup("?")));
	if (!ft_isalpha(*input) && *input != '_' && *input != '$')
		return (NULL);
	length = 1;
	while (is_valid_variable_char(input[length]))
		length++;
	var_name = track(ft_substr(input, 0, length));
	return (var_name);
}

/**
 * @brief Extracts value portion from environment variable string
 * @details Isolates variable value by locating '=' delimiter and returning
 *          substring. Handles empty values and malformed environment entries
 *          gracefully.
 *
 * @param str Environment string in "NAME=value" format (must be
 *            null-terminated)
 * @return Newly allocated string containing value portion, or empty string
 *         if no '='
 *
 * @note Caller must free returned string
 * @note Returns empty string for variables without values (e.g., "VAR=")
 * @note Returns NULL only on input NULL or malloc failure
 * @see update_expanded_str() for usage in expansion pipeline
 *
 * @code
 * char *value = trimm_expanded_str("HOME=/home/user");
 * // Returns "/home/user"
 * char *empty = trimm_expanded_str("EMPTY=");  // Returns ""
 * w_free(value); w_free(empty);
 * @endcode
 */
char	*trimm_expanded_str(const char *str)
{
	char	*pos_of_equal;

	if (!str)
		return (NULL);
	pos_of_equal = ft_strchr(str, '=');
	if (!pos_of_equal)
	{
		return (track(ft_strdup("")));
	}
	return (track(ft_strdup(pos_of_equal + 1)));
}

/**
 * @brief Resolves special variable placeholders to their values
 * @details Handles shell special variables like '$?' which expands to the
 *          exit status of the last executed command.
 *
 * @param placeholder Variable name to check (must be null-terminated)
 * @return Newly allocated string with special variable value, or NULL if not
 *         special
 *
 * @note Caller must free returned string
 * @note Currently only handles '$?' -> exit status conversion
 * @see update_expanded_str() for integration in expansion pipeline
 *
 * @code
 * char *result = resolve_special_variable("?");
 * // Returns string representation of g_signal
 * w_free(result);
 * @endcode
 */
char	*resolve_special_variable(char *placeholder)
{
	if (!placeholder)
		return (NULL);
	if (ft_strncmp(placeholder, "?", 1) == 0)
		return (track(ft_itoa(get_exit_status())));
	return (NULL);
}

/**
 * @brief Resolves environment variable to its value with fallback handling
 * @details Performs environment variable lookup and returns the value or
 *          empty string for missing variables following POSIX behavior.
 *
 * @param placeholder Variable name to lookup (must be null-terminated)
 * @param env NULL-terminated environment strings array
 * @return Newly allocated string with variable value or empty string
 *
 * @note Caller must free returned string
 * @note Missing variables return empty string (POSIX compliance)
 * @note Uses env_var_pos() and trimm_expanded_str() for resolution
 * @see update_expanded_str() for usage context
 *
 * @code
 * char *result = resolve_env_variable("HOME", env);
 * // Returns "/home/user" or "" if HOME not set
 * w_free(result);
 * @endcode
 */
char	*resolve_env_variable(char *placeholder, const char **env)
{
	int		index_env;
	char	*expanded_str;

	if (!placeholder || !env)
		return (track(ft_strdup("")));
	index_env = env_var_pos(placeholder, env);
	if (index_env == -1)
	{
		expanded_str = track(ft_strdup(""));
		if (!expanded_str)
			return (NULL);
	}
	else
	{
		expanded_str = trimm_expanded_str(env[index_env]);
		if (!expanded_str)
		{
			expanded_str = track(ft_strdup(""));
			if (!expanded_str)
				return (NULL);
		}
	}
	return (expanded_str);
}
