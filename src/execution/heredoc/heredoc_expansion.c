/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_expansion.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/24 15:06:37 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/24 15:55:19 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

/**
 * @brief Advances string pointer to next valid variable position.
 *
 * Scans the input string to find the next valid variable reference starting
 * with '$' followed by a letter, underscore or '?'. Updates the string pointer
 * to point to the character after '$' if found, or NULL if no valid variable
 * reference exists.
 *
 * @param str Pointer to string pointer that will be modified to point to
 *            the character after the next valid '$' or set to NULL.
 */
void	go_to_valid_dollar_pos_hd(char **str)
{
	char	*dollar_pos;

	if (!str || !*str || !**str)
		return ;
	dollar_pos = *str;
	while (dollar_pos && *dollar_pos)
	{
		if (*dollar_pos == '$' && (ft_isalpha(*(dollar_pos + 1)) || *(dollar_pos
					+ 1) == '_' || *(dollar_pos + 1) == '?'))
		{
			*str = ++dollar_pos;
			return ;
		}
		dollar_pos++;
	}
	*str = NULL;
}

/**
 * @brief Updates string with expanded variable value.
 *
 * Resolves the variable reference (either special variable or environment
 * variable) and performs the string fusion to replace the placeholder with
 * the expanded value.
 *
 * @param str The original string containing the variable reference.
 * @param placeholder The variable name to expand.
 * @param env Environment variables array for variable resolution.
 * @return New string with expanded variable, or NULL on error.
 */
static char	*update_expanded_str_hd(char *str, char *placeholder,
		const char **env)
{
	char	*expanded_str;

	expanded_str = resolve_special_variable(placeholder);
	if (!expanded_str)
		expanded_str = resolve_env_variable(placeholder, env);
	if (!expanded_str)
		return (cleanup_expansion_and_str_return(str, placeholder, NULL));
	return (perform_fusion_hd(str, placeholder, expanded_str));
}

/**
 * @brief Checks if string contains any variable references.
 *
 * Scans the input string for the presence of '$' characters which indicate
 * potential variable references that need expansion.
 *
 * @param str The string to check for variable references.
 * @return 1 if string contains '$', 0 otherwise.
 */
static int	is_dollar_hd(char *str)
{
	if (!str)
		return (0);
	while (*str)
	{
		if (*str == '$')
		{
			return (1);
		}
		str++;
	}
	return (0);
}

/**
 * @brief Recursively expands all variable references in a string.
 *
 * Processes the input string to find and expand all variable references
 * (both environment variables and special shell variables). Uses recursion
 * to handle nested expansions with a safety limit to prevent infinite loops.
 *
 * @param current_str The string to expand variables in.
 * @param env Environment variables array for variable resolution.
 * @return New string with all variables expanded, or original string if
 *         no expansions were needed.
 * @note Implements a recursion limit (40) to prevent stack overflow.
 */
char	*expand_hd(char *current_str, const char **env)
{
	static int	limit = 0;
	char		*var_name;
	char		*pos_of_dollar;

	pos_of_dollar = current_str;
	if (!current_str || !is_dollar_hd(current_str) || limit >= 40)
	{
		limit = 0;
		return (current_str);
	}
	go_to_valid_dollar_pos_hd(&pos_of_dollar);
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
	current_str = update_expanded_str_hd(current_str, var_name, env);
	limit++;
	return (expand_hd(current_str, env));
}
