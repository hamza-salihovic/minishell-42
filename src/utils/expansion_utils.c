/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 14:12:18 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/28 14:48:57 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Detects expandable dollar signs in string based on quote context
 * @details Scans string for '$' characters that are eligible for variable
 *          expansion. Single quotes prevent expansion while double quotes
 *          allow it.
 *
 * @param str Input string to analyze (must be null-terminated)
 * @return 1 if expandable '$' found, 0 if no expansion needed or NULL input
 *
 * @note Single-quoted sections disable expansion entirely
 * @note Double-quoted sections preserve expansion capability
 * @see expand() for expansion logic implementation
 *
 * @code
 * is_dollar("$HOME");          // Returns 1
 * is_dollar("'$HOME'");        // Returns 0 (single quoted)
 * is_dollar("\"$HOME\"");      // Returns 1 (double quoted)
 * @endcode
 */
int	is_dollar(char *str)
{
	bool	is_single_quoted;

	if (!str)
		return (0);
	is_single_quoted = false;
	while (*str)
	{
		if (*str == '\'')
		{
			is_single_quoted = !is_single_quoted;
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
 * free(name); free(special);
 * @endcode
 */
char	*parse_var_name(char *input)
{
	int		length;
	char	*var_name;

	if (!input)
		return (NULL);
	if (*input == '?')
		return (ft_strdup("?"));
	if (!ft_isalpha(*input) && *input != '_')
		return (NULL);
	length = 1;
	while (is_valid_variable_char(input[length]))
		length++;
	var_name = ft_substr(input, 0, length);
	return (var_name);
}

int	is_re_valid_for_expansion(t_redir *curr_re)
{
	return ((curr_re->type != TOKEN_REDIR_HEREDOC && curr_re->filename
			&& is_dollar(curr_re->filename)));
}
