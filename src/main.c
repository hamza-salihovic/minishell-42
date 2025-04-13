/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 16:57:14 by hasaliho          #+#    #+#             */
/*   Updated: 2025/04/13 19:01:07 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

// Global variable for exit status
//int			g_exit_status = 0;

/* static void	setup_signal_handlers(void)
{
	// TODO: Implement signal handling
}

static void	cleanup_shell(void)
{
	// TODO: Implement cleanup (free memory, reset signals, etc.)
} */
static void	token_printer_helper(t_token *token, char *s)
{
	if (!token)
		return ;
	ft_printf("Token Type: %s: Value: %s\n", s, token->value);
}

void	token_printer(t_token *token)
{
	while (token)
	{
		if (token->type == TOKEN_WORD)
			token_printer_helper(token, "token_word");
		else if (token->type == TOKEN_REDIR_IN)
			token_printer_helper(token, "TOKEN_REDIR_IN");
		else if (token->type == TOKEN_REDIR_OUT)
			token_printer_helper(token, "TOKEN_REDIR_OUT");
		else if (token->type == TOKEN_REDIR_APPEND)
			token_printer_helper(token, "TOKEN_REDIR_APPEND");
		else if (token->type == TOKEN_REDIR_HEREDOC)
			token_printer_helper(token, "TOKEN_REDIR_HEREDOC");
		else if (token->type == TOKEN_PIPE)
			token_printer_helper(token, "TOKEN_PIPE");
		else if (token->type == TOKEN_EOF)
			token_printer_helper(token, "TOKEN_EOF");
		token = token->next;
	}
}

int	main(int argc, char **argv, char **envp)
{
	char	*input;
	t_token	*token;

	(void)argc;
	(void)argv;
	(void)envp;
	while (1)
	{
		input = readline("minishell> ");
		if (!input)
		{
			printf("\nexit\n");
			break ;
		}
		if (*input)
		{
			add_history(input);
			ft_printf("%s\n", input);
			token = parse_input_to_tokens(input);
			token_printer(token);
		}
		free(input);
		free_token_list(&token);
	}
	return (free_token_list(&token), g_exit_status);
}
