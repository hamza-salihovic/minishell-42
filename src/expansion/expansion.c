/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 10:57:25 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/25 14:58:31 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Advances string position past quote characters while tracking quote state
 * @details Processes single and double quote transitions to maintain proper quote context.
 *          Handles quote toggling logic where matching quotes close quote sections.
 *
 * @param quote_type Pointer to current quote state tracker ('\0' = no quotes, '\'' or '"' = active quote)
 * @param str Input string starting at current processing position (must be null-terminated)
 * @return Number of consecutive quote characters processed from current position
 *
 * @note Modifies quote_type state based on quote matching rules
 * @see remove_quotes() for usage context
 *
 * @code
 * char quote_state = '\0';
 * int skipped = skip_quotes(&quote_state, "\"hello");  // Returns 1, quote_state = '"'
 * @endcode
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
 * @brief Strips quote characters from string while preserving quoted content
 * @details Performs in-place quote removal by shifting characters and reallocating memory.
 *          Maintains quote context tracking to handle nested and mixed quote types correctly.
 *
 * @param str_ptr Double pointer to target string (must point to malloc'd memory or NULL)
 * @return void
 *
 * @note Original string memory is freed and replaced with new allocation
 * @note Caller retains ownership of final string - must free when done
 * @note Function is safe with NULL input (no-op)
 * @see skip_quotes() for quote processing logic
 *
 * @code
 * char *str = ft_strdup("'hello' \"world\"");
 * remove_quotes(&str);  // str becomes "hello world"
 * free(str);
 * @endcode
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
 * @brief Locates environment variable position by name in environment array
 * @details Performs linear search through NULL-terminated environment strings array.
 *          Matches variable names using prefix comparison up to '=' delimiter.
 *
 * @param name Variable name to search for (must be null-terminated, no '=' suffix)
 * @param env NULL-terminated array of "NAME=value" environment strings
 * @return Array index of matching environment variable, or -1 if not found
 *
 * @note Returns -1 for NULL inputs or variable not found
 * @note Uses prefix matching - exact name length comparison prevents partial matches
 * @see update_expanded_str() for usage context
 *
 * @code
 * const char *env[] = {"HOME=/home/user", "PATH=/bin", NULL};
 * int pos = tmp_env_var_pos("HOME", env);  // Returns 0
 * @endcode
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
        if (ft_strncmp(env[i], name, len) == 0 && env[i][len] == '=')
            return i;
        i++;
    }
    return (-1);
}

/**
 * @brief Detects expandable dollar signs in string based on quote context
 * @details Scans string for '$' characters that are eligible for variable expansion.
 *          Single quotes prevent expansion while double quotes allow it.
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

/**
 * @brief Extracts valid variable name from input string following shell naming rules
 * @details Parses variable names according to POSIX shell conventions. Handles special
 *          variables like '$?' and validates identifier character sets.
 *
 * @param input String starting at potential variable name (must be null-terminated)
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
char    *parse_var_name(char *input)
{
    int     length;
    char    *var_name;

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

/**
 * @brief Extracts value portion from environment variable string
 * @details Isolates variable value by locating '=' delimiter and returning substring.
 *          Handles empty values and malformed environment entries gracefully.
 *
 * @param str Environment string in "NAME=value" format (must be null-terminated)
 * @return Newly allocated string containing value portion, or empty string if no '='
 *
 * @note Caller must free returned string
 * @note Returns empty string for variables without values (e.g., "VAR=")
 * @note Returns NULL only on input NULL or malloc failure
 * @see update_expanded_str() for usage in expansion pipeline
 *
 * @code
 * char *value = trimm_expanded_str("HOME=/home/user");  // Returns "/home/user"
 * char *empty = trimm_expanded_str("EMPTY=");           // Returns ""
 * free(value); free(empty);
 * @endcode
 */
char *trimm_expanded_str(const char *str)
{
    char *pos_of_equal;

    if (!str)
        return (NULL);
    pos_of_equal = ft_strchr(str, '=');
    if (!pos_of_equal)
    {
        return (ft_strdup(""));
    }
    return (ft_strdup(pos_of_equal + 1));
}

/**
 * @brief Replaces variable placeholder with expanded value in source string
 * @details Performs string substitution by locating placeholder and replacing with value.
 *          Handles memory allocation and string reconstruction with proper size calculation.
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
char *fusion_str(char *src, char *placeholder, char *value)
{
    char    *begin;
    char    *fusion;
    char    *fusion_begin;
    size_t    size_malloc;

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

/**
 * @brief Resolves variable placeholder to expanded value using environment lookup
 * @details Orchestrates variable expansion by handling special variables and environment
 *          lookups. Manages memory allocation and cleanup for expansion pipeline.
 *
 * @param str Original string segment containing variable (will be freed)
 * @param placeholder Variable name to expand (will be freed)
 * @param env NULL-terminated environment strings array
 * @return Newly allocated string with variable expanded, or original on failure
 *
 * @note Frees input str and placeholder parameters automatically
 * @note Special variable "?" expands to global exit status (g_exit_status)
 * @note Missing variables expand to empty string (POSIX behavior)
 * @note Returns original str on malloc failures (graceful degradation)
 * @see expand() for recursive expansion context
 *
 * @code
 * char *result = update_expanded_str(ft_strdup("$HOME"), ft_strdup("HOME"), env);
 * // Returns expanded path, original strings freed automatically
 * @endcode
 */
char *update_expanded_str(char *str, char *placeholder, const char **env)
{
    int index_env;
    char *expanded_str;
    char *fusion;

    if (ft_strncmp(placeholder, "?", 1) == 0)
    {
        expanded_str = ft_itoa(g_exit_status);
        if (!expanded_str)
        {
            if(placeholder) 
                free(placeholder);
            return str;
        }
    }
    else
    {
        index_env = tmp_env_var_pos(placeholder, env);

        if (index_env == -1) {
            expanded_str = ft_strdup("");
            if (!expanded_str) {
                if(placeholder) free(placeholder);
                return str; 
            }
        } else {
            expanded_str = trimm_expanded_str(env[index_env]);
            if (!expanded_str) {
                expanded_str = ft_strdup("");
                if (!expanded_str) {
                    if(placeholder) free(placeholder);
                    return str;
                }
            }
        }
    }

    fusion = fusion_str(str, placeholder, expanded_str);

    if(str)
        free(str);
    if(placeholder)
        free(placeholder);
    if(expanded_str)
        free(expanded_str);

    return (fusion);
}

/**
 * @brief Recursively expands environment variables in string
 * @details Implements complete variable expansion by locating '$' tokens and resolving
 *          them through environment lookups. Uses recursive processing for nested expansions.
 *
 * @param current_str String to process for variable expansion (ownership transferred)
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
char *expand(char *current_str, const char **env)
{
    char *var_name;
    int i = 0;

    if(!current_str || !is_dollar(current_str))
        return current_str; 

    while(current_str[i] && current_str[i] != '$')
    {
        i++;
    }

    if(current_str[i] == '\0' || current_str[i+1] == '\0') 
        return current_str; 

    i++;
    var_name = parse_var_name(current_str + i); 

    if(!var_name)
    {
        return current_str; 
    }

    current_str = update_expanded_str(current_str, var_name, env);

    return expand(current_str, env); 
}

/**
 * @brief Applies variable expansion and quote removal to command pipeline
 * @details Traverses command list and processes all arguments and redirections for
 *          variable expansion. Handles heredoc exclusions and maintains command structure.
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
void expander_loop(t_command *commands, const char **env)
{
    t_redir *curr_re;
    t_command *curr;
    int i;

    curr = commands;
    while(curr)
    {
        i = 0;
        curr_re = curr->redirects;
        while (curr->args && curr->args[i])
        {
            if(is_dollar(curr->args[i]))
                curr->args[i] = expand(curr->args[i], env);
            remove_quotes(&curr->args[i]);
            i++;
        }
        while (curr_re)
        {
            if(curr_re->type != TOKEN_REDIR_HEREDOC && curr_re->filename && is_dollar(curr_re->filename))
                curr_re->filename = expand(curr_re->filename, env);
            if(curr_re->type != TOKEN_REDIR_HEREDOC)
                remove_quotes(&curr_re->filename);
            curr_re = curr_re->next;
        }
        curr = curr->next;
    }
}
