/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 10:57:25 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/25 11:35:12 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/* int	expand(int newest_exit, t_command *commands)
{
	
} */

/**
 * @brief Skips over quoted sections in a string
 * 
 * This function processes single and double quotes in a string and keeps track
 * of the current quote state. It determines how many characters to skip when
 * processing quotes.
 * 
 * @param quote_type Pointer to a char that tracks the current quote state
 *                  ('\0' means not in quotes, '\'' or '\"' indicates quote type)
 * @param str The string to process, starting at the current position
 * @return int Number of characters to skip (length of the quoted section)
 */
static int    skip_quotes(char *quote_type, char *str)
{
    int    char_index;

    char_index = 0;
    while ((str[char_index] == '\'' || str[char_index] == '\"'))
    {
        if (*quote_type == '\0')
            *quote_type = str[char_index];
        else if (str[char_index] != *quote_type)
            break ;
        else
            *quote_type = '\0';
        char_index++;
    }
    return (char_index);
}

/**
 * @brief Removes quotes from a string
 * 
 * This function processes a string and removes any single or double quotes
 * while preserving the content between them. It handles nested quotes and
 * maintains proper quoting context.
 * 
 * @param str_ptr Pointer to a string pointer that will be modified in-place
 *               (memory is freed and reallocated during the process)
 * @return void
 * 
 * @note The function will free the original string and allocate a new one
 *       using ft_strdup
 */
void    remove_quotes(char **str_ptr)
{
    char    *new_delimiter;
    char    *delimiter;
    char    quote_type;
    int        char_index;

    if (!str_ptr || !(*str_ptr))
        return ;
    delimiter = *str_ptr;
    quote_type = '\0';
    char_index = 0;
    while (*delimiter)
    {
        char_index += skip_quotes(&quote_type, delimiter + char_index);
        if (!delimiter[char_index])
            break ;
        if (char_index > 0)
            *delimiter = delimiter[char_index];
        delimiter++;
    }
    *delimiter = '\0';
    new_delimiter = ft_strdup(*str_ptr);
    free(*str_ptr);
    *str_ptr = new_delimiter;
}

/**
 * @brief Finds the index of an environment variable in an environment array.
 *
 * This function searches for an environment variable specified by `name` within
 * the `env` array. The `env` array is expected to be a NULL-terminated array
 * of strings, where each string is in the format "NAME=value".
 * The comparison is done by checking if the `name` matches the part of an
 * environment string before the '=' character.
 *
 * @param name The name of the environment variable to find.
 * @param env The NULL-terminated array of environment strings.
 * @return int Returns the index of the environment variable in the `env` array
 *             if found. Returns -1 if the variable is not found, or if `name`
 *             or `env` is NULL.
 */
static int tmp_env_var_pos(const char *name, const char **env)
{
    int i = 0;
    size_t len;

    if (!name || !env)
        return (-1);
    len = ft_strlen(name);
    while (env[i])
    {
        // Compare up to '='
        if (ft_strncmp(env[i], name, len) == 0 && env[i][len] == '=')
            return i;
        i++;
    }
    return (-1);
}

/**
 * @brief Checks if a string contains a dollar sign '$' not enclosed in single quotes.
 *
 * This function iterates through the input string `str` to determine if there's a
 * dollar sign that should be considered for variable expansion. A dollar sign
 * is considered for expansion if it is not within a single-quoted section of
 * the string. Double quotes do not prevent expansion.
 *
 * @param str The string to check.
 * @return int Returns 1 if an unquoted dollar sign is found, 0 otherwise.
 *             Also returns 0 if the input string is NULL.
 */
int is_dollar(char *str)
{
    bool is_single_quoted;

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

char    *parse_var_name(char *input)
{
    int     length;
    char    *var_name;

    if (!input)
        return (NULL);
    
    // Handle special variable $?
    if (*input == '?')
        return (ft_strdup("?"));
    
    // Handle regular variables
    if (!ft_isalpha(*input) && *input != '_')
        return (NULL); // Invalid start character

    length = 1;
    // Check remaining characters with your helper function
    while (is_valid_variable_char(input[length]))
        length++;

    var_name = ft_substr(input, 0, length);
    return (var_name);
}

char *trimm_expanded_str(const char *str) //good one
{
	char *pos_of_equal;

	if (!str)  // Check if the input string is NULL
		return (NULL);
	pos_of_equal = ft_strchr(str, '=');
	if(!pos_of_equal)
	{
		return (ft_strdup(""));
	}
	return (ft_strdup(pos_of_equal + 1));
}

char *fusion_str(char *src, char *placeholder, char *value)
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
	if (ft_strncmp(src, placeholder, ft_strlen(src)) == 0 && ft_strlen(placeholder) <= ft_strlen(src))
		return (ft_strdup(value));
	begin = ft_strnstr(src, placeholder, ft_strlen(src));
	if (!begin)
		return (ft_strdup(src));
	size_malloc = ((ft_strlen(src)) - (ft_strlen(placeholder)) + (ft_strlen(value)));
    fusion = w_malloc(size_malloc + 1);
	fusion_begin = fusion;
	while(src && *src)
	{
		if(src < begin && *src == '$')
			src++;
		if(src == begin)
		{
			src += ft_strlen(placeholder);
			if(*value)
				ft_memcpy(fusion, value, ft_strlen(value));
			fusion += ft_strlen(value);
		}
		if(!*src)
			break;
		*fusion++ = *src++;
	}
	*fusion = '\0';
	return (fusion_begin);
}

char *update_expanded_str(char *str, char *placeholder, const char **env)
{
int index_env;
char *expanded_str;
char *fusion;

// Handle special variable $?
if (ft_strncmp(placeholder, "?", 1) == 0)
{
    expanded_str = ft_itoa(g_exit_status);
    if (!expanded_str)
    {
        if(placeholder) 
            free(placeholder);
        return str; // Malloc failure
    }
}
else
{
    index_env = tmp_env_var_pos(placeholder, env);

    if (index_env == -1) { // Variable not found in env
        expanded_str = ft_strdup(""); // Expand to empty string
        if (!expanded_str) {
            // Malloc failure, critical. For now, returning original 'str' might be safest
            // though it means expansion didn't fully happen.
            // Consider proper error handling for your shell.
            if(placeholder) free(placeholder); // Free placeholder as it's not used
            return str; 
        }
    } else {
        expanded_str = trimm_expanded_str(env[index_env]);
        if (!expanded_str) { // trimm_expanded_str could return NULL (e.g. malloc fail, or var like "EMPTY_VAR=")
            expanded_str = ft_strdup(""); // Default to empty string
            if (!expanded_str) {
                if(placeholder) free(placeholder);
                return str; // Malloc failure
            }
        }
    }
}

// fusion_str does not free its inputs src, placeholder, or value.
// It returns a new string, or a strdup of src, or "".
fusion = fusion_str(str, placeholder, expanded_str);

if(str) // Free the original string segment that is being replaced.
free(str);
if(placeholder) // Free the parsed variable name.
free(placeholder);
if(expanded_str) // Free the fetched and trimmed variable value.
free(expanded_str);

return (fusion);
}

char *expand(char *current_str, const char **env) // Renamed for clarity
{
	char *var_name; // Changed from new_value for clarity
	int i = 0;

	if(!current_str || !is_dollar(current_str)) // Added NULL check for current_str
		return current_str; 
	
	while(current_str[i] && current_str[i] != '$')
	{
		i++;
	}

	// No $ found or $ is at the end of the string with nothing after it.
	if(current_str[i] == '\0' || current_str[i+1] == '\0') 
		return current_str; 
	
	i++; // Move past '$' to the start of the potential variable name
	var_name = parse_var_name(current_str + i); 
	
	if(!var_name) // No valid variable name found after $ (e.g., "$$"", "$=", "$ followed by space")
	{
		// In this case, bash often treats $ as a literal if not followed by a valid var name start.
		// Your current parse_var_name returns NULL.
		// Depending on desired shell behavior, you might want to just return current_str.
		return current_str; 
	}

	// update_expanded_str frees the 'current_str' it receives and 'var_name'.
	// It returns a newly allocated string.
	current_str = update_expanded_str(current_str, var_name, env);
	
	// Recursively expand the new string, as it might contain more variables (e.g., VAR="val$OTHER_VAR")
	return expand(current_str, env); 
}

void expander_loop(t_command *commands, const char **env)
{
	t_redir *curr_re;
	t_command *curr;
	int i;

	curr = commands;
	while(curr)
	{
		i = 0; // Reset i for each command
		curr_re = curr->redirects;
		while (curr->args && curr->args[i]) // Check curr->args is not NULL
		{
			if(is_dollar(curr->args[i]))
				curr->args[i] = expand(curr->args[i], env); // Update pointer
			remove_quotes(&curr->args[i]);
			i++;
		}
		while (curr_re)
		{
			if(curr_re->type != TOKEN_REDIR_HEREDOC && curr_re->filename && is_dollar(curr_re->filename)) // Use curr_re->filename
				curr_re->filename = expand(curr_re->filename, env); // Update pointer & use curr_re->filename
			if(curr_re->type != TOKEN_REDIR_HEREDOC)
				remove_quotes(&curr_re->filename);
			curr_re = curr_re->next;
		}
		curr = curr->next;
	}
}
