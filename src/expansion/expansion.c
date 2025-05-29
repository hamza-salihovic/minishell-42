/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 10:57:25 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/28 17:24:23 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Replaces variable placeholder with expanded value in source string
 * @details Performs string substitution by locating placeholder and replacing
 *          with value. Handles memory allocation and string reconstruction
 *          with proper size calculation.
 *
 * @param src Original string containing placeholder (must be null-terminated)
 * @param placeholder Variable placeholder to replace (e.g., "$HOME")
 * @param value Replacement value string (must be null-terminated)
 * @return Newly allocated string with substitution performed
 *
 * @note Caller must free returned string
 * @note Returns duplicated src if placeholder not found
 * @note Returns empty string if value is NULL or src is empty
 * @note Uses w_malloc() for memory allocation (wrapper function)
 * @see update_expanded_str() for integration in expansion pipeline
 *
 * @code
 * char *result = fusion_str("echo $HOME/file", "$HOME", "/home/user");
 * // Returns "echo /home/user/file"
 * free(result);
 * @endcode
 */
char	*fusion_str(char *src, char *placeholder, char *value)
{
	char	*begin;
	char	*fusion;
	char	*fusion_begin;
	size_t	size_malloc;

	if (!src)
		return (NULL);
	if (!value || src[0] == '\0')
		return (ft_strdup(""));
	if (!placeholder || placeholder[0] == '\0')
		return (ft_strdup(src));
	if (ft_strncmp(src, placeholder, ft_strlen(src)) == 0
		&& ft_strlen(placeholder) <= ft_strlen(src))
		return (ft_strdup(value));
	begin = ft_strnstr(src, placeholder, ft_strlen(src));
	if (!begin)
		return (ft_strdup(src));
	size_malloc = ((ft_strlen(src)) - (ft_strlen(placeholder))
			+ (ft_strlen(value)));
	fusion = w_malloc(size_malloc + 1);
	fusion_begin = fusion;
	while (src && *src)
	{
		if (src < begin && *src == '$')
			src++;
		if (src == begin)
		{
			src += ft_strlen(placeholder);
			if (*value)
				ft_memcpy(fusion, value, ft_strlen(value));
			fusion += ft_strlen(value);
		}
		if (!*src)
			break ;
		*fusion++ = *src++;
	}
	*fusion = '\0';
	return (fusion_begin);
}

/**
 * @brief Orchestrates variable expansion using specialized helper functions
 * @details Coordinates the complete variable expansion process by delegating
 *          to specialized functions for special variables, environment lookup,
 *          and string substitution with proper cleanup handling.
 *
 * @param str Original string segment containing variable (will be freed)
 * @param placeholder Variable name to expand (will be freed)
 * @param env NULL-terminated environment strings array
 * @return Newly allocated string with variable expanded, or original on
 *         failure
 *
 * @note Frees input str and placeholder parameters automatically
 * @note Uses resolve_special_variable() for special cases like "?"
 * @note Uses resolve_env_variable() for environment variable lookup
 * @note Uses perform_fusion() for final string replacement and cleanup
 * @note Returns original str on malloc failures (graceful degradation)
 * @see expand() for recursive expansion context
 * @see resolve_special_variable(), resolve_env_variable(), perform_fusion()
 *
 * @code
 * char *result = update_expanded_str(ft_strdup("$HOME"),
 *                                    ft_strdup("HOME"), env);
 * // Returns expanded path, original strings freed automatically
 * @endcode
 */
char	*update_expanded_str(char *str, char *placeholder, const char **env)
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
 * @brief Recursively expands environment variables in string
 * @details Implements complete variable expansion by locating '$' tokens and
 *          resolving them through environment lookups. Uses recursive
 *          processing for nested expansions.
 *
 * @param current_str String to process for variable expansion (ownership
 *                    transferred)
 * @param env NULL-terminated environment strings array
 * @return Newly allocated string with all variables expanded
 *
 * @note Input string ownership transfers to function (may be freed internally)
 * @note Recursive design handles nested variable references
 * @note Returns original string if no expansion needed or on parse errors
 * @note Depends on parse_var_name() and update_expanded_str() for processing
 * @see expander_loop() for command-level expansion coordination
 *
 * @code
 * char *result = expand(ft_strdup("$HOME/$USER"), env);
 * // Returns "/home/john/john" (assuming appropriate env values)
 * free(result);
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
 * @brief Applies variable expansion and quote removal to command pipeline
 * @details Traverses command list and processes all arguments and redirections
 *          for variable expansion. Handles heredoc exclusions and maintains
 *          command structure.
 *
 * @param commands Linked list of parsed commands (modified in-place)
 * @param env NULL-terminated environment strings array
 * @return void
 *
 * @note Modifies command arguments and redirection filenames in-place
 * @note Skips expansion in heredoc contexts (TOKEN_REDIR_HEREDOC)
 * @note Applies both expansion and quote removal sequentially
 * @note Handles NULL argument arrays safely
 * @see expand() and remove_quotes() for individual string processing
 *
 * @code
 * expander_loop(parsed_commands, environ);
 * // All $VAR references expanded, quotes removed from arguments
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
