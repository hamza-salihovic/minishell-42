/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_parser.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 14:49:43 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/25 13:30:31 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Processes redirection token and adds it to command's redirection list
 * @details Creates redirection structure from current token and advances token pointer.
 *          Handles memory allocation failures by cleaning up command resources.
 *
 * @param current Double pointer to current token position (advanced on success)
 * @param cmd Command structure to add redirection to (modified in-place)
 * @return true if redirection processed successfully, false on allocation failure
 *
 * @note Advances current token pointer to next token after redirection
 * @note Calls free_commands() on failure to prevent memory leaks
 * @note Modifies cmd->redirects list by adding new redirection
 * @see create_redir(), add_redir() for redirection management functions
 *
 * @code
 * if (!process_redirection(&current, cmd))
 *     return NULL;  // Command cleanup already handled
 * @endcode
 */
static bool    process_redirection(t_token **current, t_command *cmd)
{
    t_redir    *redir;

    redir = create_redir(current);
    if (!redir)
    {
        free_commands(cmd);
        return (false);
    }
    add_redir(&cmd->redirects, redir);
    *current = (*current)->next;
    return (true);
}

/**
 * @brief Processes argument token and adds it to command's argument array
 * @details Duplicates token value into command arguments array and advances indices.
 *          Handles memory allocation failures with proper error reporting and cleanup.
 *
 * @param current Double pointer to current token position (advanced on success)
 * @param cmd Command structure to add argument to (args array modified)
 * @param i Pointer to argument array index (incremented on success)
 * @return true if argument processed successfully, false on allocation failure
 *
 * @note Increments argument index after successful string duplication
 * @note Prints error message to STDERR on memory allocation failure
 * @note Calls free_commands() on failure to prevent memory leaks
 * @see ft_strdup() for string duplication function
 *
 * @code
 * int arg_index = 0;
 * if (!process_argument(&current, cmd, &arg_index))
 *     return NULL;  // Error handling completed
 * @endcode
 */
static bool    process_argument(t_token **current, t_command *cmd, int *i)
{
    cmd->args[*i] = ft_strdup((*current)->value);
    if (!cmd->args[(*i)++])
    {
        free_commands(cmd);
        ft_putstr_fd("Memory allocation error\n", STDERR_FILENO);
        return (false);
    }
    *current = (*current)->next;
    return (true);
}

/**
 * @brief Parses single command from token stream until pipe or end
 * @details Constructs command structure by processing arguments and redirections sequentially.
 *          Validates syntax before parsing and handles various token types appropriately.
 *
 * @param tokens Double pointer to token list (modified to point after parsed command)
 * @return Newly allocated command structure, or NULL on syntax/allocation errors
 *
 * @note Advances tokens pointer to position after parsed command
 * @note Performs syntax validation before attempting to parse
 * @note Stops parsing at TOKEN_PIPE or end of token stream
 * @note Caller must free returned command using free_commands()
 * @see validate_syntax(), init_command() for parsing prerequisites
 *
 * @code
 * t_command *cmd = parse_command(&token_list);
 * if (!cmd) {
 *     // Syntax error or allocation failure
 *     return NULL;
 * }
 * @endcode
 */
t_command    *parse_command(t_token **tokens)
{
    t_command    *cmd;
    t_token    *current;
    int    i;

    current = *tokens;
    if (validate_syntax(tokens) == false)
        return (ft_putstr_fd("Syntax error\n", STDERR_FILENO), NULL);
    if (!current)
        return (NULL);
    cmd = init_command(current);
    if (!cmd)
        return (NULL);
    i = 0;
    while (current && current->type != TOKEN_PIPE)
    {
        if (is_redirection(current->type))
        {
            if (!process_redirection(&current, cmd))
                return (NULL);
        }
        else if (!process_argument(&current, cmd, &i))
            return (NULL);
    }
    *tokens = current;
    return (cmd);
}

/**
 * @brief Constructs complete command pipeline from token stream
 * @details Parses multiple commands separated by pipes into linked command list.
 *          Handles complex pipelines with proper error recovery and memory management.
 *
 * @param tokens Double pointer to complete token list (typically from tokenizer)
 * @return Head of command linked list, or NULL on parsing failures
 *
 * @note Creates linked list of commands connected by pipes
 * @note Handles pipe token advancement automatically
 * @note Performs complete cleanup on any parsing failure
 * @note Caller must free returned list using free_commands()
 * @see parse_command(), add_command() for individual command processing
 *
 * @code
 * t_command *pipeline = create_commandlst(&tokens);
 * if (!pipeline) {
 *     // Parsing failed, tokens may be malformed
 *     return;
 * }
 * execute_pipeline(pipeline);
 * free_commands(pipeline);
 * @endcode
 */
t_command    *create_commandlst(t_token **tokens)
{
    t_command    *cmd_head;
    t_command    *cmd;
    t_token    *current_token;
    t_token    *token_copy;

    cmd_head = NULL;
    current_token = *tokens;
    while (current_token)
    {
        token_copy = current_token;
        cmd = parse_command(&token_copy);
        if (!cmd)
        {
            free_commands(cmd_head);
            return (NULL);
        }
        add_command(&cmd_head, cmd);
        if (token_copy && token_copy->type == TOKEN_PIPE)
            current_token = token_copy->next;
        else
            current_token = token_copy;
    }
    return (cmd_head);
}
