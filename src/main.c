/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 16:57:14 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/04 14:59:29 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

// Global variable for exit status
int			g_exit_status = 0;

/* static void	setup_signal_handlers(void)
{
	// TODO: Implement signal handling
}

static void	cleanup_shell(void)
{
	// TODO: Implement cleanup (free memory, reset signals, etc.)
} */
/*
static void	print_token(t_token *token)
{
	const char	*type_str;
	int			i;

	i = 20;
	if (token->type == TOKEN_WORD)
		type_str = "WORD";
	else if (token->type == TOKEN_PIPE)
		type_str = "PIPE";
	else if (token->type == TOKEN_REDIR_IN)
		type_str = "REDIR_IN";
	else if (token->type == TOKEN_REDIR_OUT)
		type_str = "REDIR_OUT";
	else if (token->type == TOKEN_REDIR_APPEND)
		type_str = "REDIR_APPEND";
	else if (token->type == TOKEN_REDIR_HEREDOC)
		type_str = "REDIR_HEREDOC";
	else
		type_str = "UNKNOWN";
	ft_printf("  %s", type_str);
	i = i - ft_strlen(type_str);
	while (i-- > 0)
		ft_printf(" ");
	ft_printf(": '%s'\n", token->value);
}

static void	token_printer(t_token *tokens)
{
	t_token	*current;

	ft_printf("Tokens:\n");
	current = tokens;
	while (current)
	{
		print_token(current);
		current = current->next;
	}
}
*/

void	main_cleanup(char **input, t_token **token)
{
	if (input && *input)
	{
		free(*input);
		*input = NULL;
	}
	if (token)
		free_token_list(token);
}

int	main(int argc, char **argv, char **envp)
{
	(void)argc;
	(void)argv;
	char		*input = NULL;
	t_token		*token = NULL;
	t_command	*commands = NULL;
	char		**env_copy = deep_copy_string_array((const char **)envp);
	int			last_exit = 0;

	set_signals(false);
	while (1)
	{
		input = readline("minishell> ");
		if (g_exit_status == (128 + SIGINT))
		{
			last_exit = g_exit_status;
			g_exit_status = 0;
		}
		if (!input)
			break ;
		add_history(input);
		token = parse_input_to_tokens(input);
		commands = create_commandlst(&token);
		main_cleanup(&input, &token);
		expander_loop(commands, (const char **)env_copy);
		last_exit = execute(last_exit, commands, &env_copy);
		if (single_exit_command(commands))
			break ;
		if (commands)
		{
			free_commands(commands);
			commands = NULL;
		}
	}
	rl_clear_history();
	if (commands)
	{
		free_commands(commands);
		commands = NULL;
	}
	free_pointer_array((void **)env_copy);
	ft_putstr_fd("exit\n", STDERR_FILENO);
	return (g_exit_status);
}
