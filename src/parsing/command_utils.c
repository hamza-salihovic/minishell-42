/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 15:01:52 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/25 13:55:12 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Counts the number of argument tokens in a command sequence
 * @details Traverses token list until pipe or end, counting only word tokens while
 *          skipping redirection tokens and their associated filenames.
 *
 * @param start First token of the command sequence to analyze
 * @return Number of argument tokens found, or -1 on malformed redirection syntax
 *
 * @note Stops counting at TOKEN_PIPE or end of token list
 * @note Validates redirection syntax (redirection must be followed by word token)
 * @note Only TOKEN_WORD tokens contribute to the argument count
 * @see init_command() for usage in command structure allocation
 *
 * @code
 * int args = count_command_args(token_list);
 * if (args == -1) {
 *     // Syntax error in redirections
 *     return NULL;
 * }
 * @endcode
 */
static int    count_command_args(t_token *start)
{
    int        count;
    t_token    *current;

    count = 0;
    current = start;
    while (current && current->type != TOKEN_PIPE)
    {
        if (is_redirection(current->type))
        {
            if (!current->next || current->next->type != TOKEN_WORD)
                return (-1);
            current = current->next;
        }
        else if (current->type == TOKEN_WORD)
        {
            count++;
            current = current->next;
        }
    }
    return (count);
}

/**
 * @brief Initializes new command structure with pre-allocated argument array
 * @details Allocates command structure and argument array based on token analysis.
 *          Performs argument counting to determine proper array size with NULL termination.
 *
 * @param start First token of the command sequence to initialize from
 * @return Newly allocated command structure, or NULL on allocation failure
 *
 * @note Caller must free returned structure using free_commands()
 * @note Argument array is NULL-terminated and pre-sized based on token count
 * @note Sets redirects and next pointers to NULL for clean initialization
 * @note Performs cleanup on partial allocation failures
 * @see count_command_args(), free_commands() for related operations
 *
 * @code
 * t_command *cmd = init_command(token_start);
 * if (!cmd) {
 *     // Memory allocation failed
 *     return NULL;
 * }
 * @endcode
 */
t_command    *init_command(t_token *start)
{
    t_command    *cmd;
    int        arg_count;
    t_token    *current;

    current = start;
    cmd = w_calloc(1, sizeof(t_command));
    if (!cmd)
        return (NULL);
    arg_count = count_command_args(current);
    cmd->args = w_calloc(arg_count + 1, sizeof(char *));
    if (!cmd->args)
    {
        free(cmd);
        return (NULL);
    }
    cmd->args[arg_count] = NULL;
    cmd->redirects = NULL;
    cmd->next = NULL;
    return (cmd);
}

/**
 * @brief Appends command to the end of command linked list
 * @details Traverses existing command list to find tail and links new command.
 *          Handles empty list initialization and maintains proper list structure.
 *
 * @param cmd_list Double pointer to command list head (modified if list was empty)
 * @param new_cmd Command structure to append to list (must be valid)
 * @return void
 *
 * @note Modifies cmd_list to point to new_cmd if list was initially empty
 * @note Safe with NULL cmd_list or new_cmd (no-op)
 * @note Maintains existing list structure while extending it
 * @see init_command(), parse_command() for command creation context
 *
 * @code
 * t_command *pipeline = NULL;
 * add_command(&pipeline, new_cmd);
 * // pipeline now points to new_cmd if it was the first
 * @endcode
 */
void    add_command(t_command **cmd_list, t_command *new_cmd)
{
    t_command    *current;

    if (!cmd_list || !new_cmd)
        return ;
    if (!*cmd_list)
    {
        *cmd_list = new_cmd;
        return ;
    }
    current = *cmd_list;
    while (current->next)
        current = current->next;
    current->next = new_cmd;
}
