/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 10:38:26 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/25 13:26:28 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Deallocates NULL-terminated string array and all contained strings
 * @details Performs deep deallocation by freeing each string element followed by
 *          the array pointer itself. Safe for arrays created by ft_split() and similar functions.
 *
 * @param array NULL-terminated array of string pointers (can be NULL)
 * @return void
 *
 * @note Function is safe with NULL input (no-op)
 * @note All string elements must be heap-allocated or NULL
 * @note Array pointer becomes invalid after this call
 * @see free_commands() for usage in command cleanup context
 *
 * @code
 * char **args = ft_split("ls -la", ' ');
 * free_string_array(args);  // Frees all strings and array
 * @endcode
 */
void    free_string_array(char **array)
{
    int    i;

    if (!array)
        return ;
    i = 0;
    while (array[i])
    {
        free(array[i]);
        i++;
    }
    free(array);
}

/**
 * @brief Deallocates redirection linked list and resets pointer to NULL
 * @details Traverses redirection list freeing filename strings and node structures.
 *          Ensures complete cleanup of redirection chain with NULL-safe operations.
 *
 * @param redir Double pointer to redirection list head (modified to NULL)
 * @return void
 *
 * @note Resets redir pointer to NULL after deallocation
 * @note Safe with NULL input or empty lists
 * @note Frees filename strings before freeing node structures
 * @see free_commands() for integration in command cleanup pipeline
 *
 * @code
 * t_redir *redirects = parse_redirections(tokens);
 * free_redir(&redirects);  // redirects becomes NULL
 * @endcode
 */
void    free_redir(t_redir **redir)
{
    t_redir    *current;
    t_redir    *next_redir;

    if (!redir || !*redir)
        return ;
    current = *redir;
    while (current)
    {
        next_redir = current->next;
        if (current->filename)
            free(current->filename);
        free(current);
        current = next_redir;
    }
    *redir = NULL;
}

/**
 * @brief Deallocates complete command pipeline with all associated resources
 * @details Performs comprehensive cleanup of command linked list including arguments,
 *          redirections, and command structures. Handles complex nested deallocations safely.
 *
 * @param cmd Head of command linked list to deallocate (can be NULL)
 * @return void
 *
 * @note Recursively cleans up all command nodes and their dependencies
 * @note Calls free_redir() and free_string_array() for proper cleanup
 * @note Safe with NULL input or empty command lists
 * @see free_redir(), free_string_array() for component cleanup functions
 *
 * @code
 * t_command *commands = parse_command_line(input);
 * free_commands(commands);  // Complete pipeline cleanup
 * @endcode
 */
void    free_commands(t_command *cmd)
{
    t_command    *current;
    t_command    *next_cmd;

    if (!cmd)
        return ;
    current = cmd;
    while (current)
    {
        next_cmd = current->next;
        if (current->redirects)
            free_redir(&current->redirects);
        if (current->args)
            free_string_array(current->args);
        free(current);
        current = next_cmd;
    }
}
