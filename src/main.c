/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 16:57:14 by hasaliho          #+#    #+#             */
/*   Updated: 2025/04/12 18:37:45 by hasaliho         ###   ########.fr       */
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

void token_printer(t_token *token)
{
	while (token)
	{
		if(token->type == TOKEN_WORD)
		ft_printf("token_word\n");
		else if(token->type == TOKEN_REDIR_IN)
		ft_printf(">");
		else if(token->type == TOKEN_REDIR_OUT)
		ft_printf("<");
		else if(token->type == TOKEN_REDIR_APPEND)
		ft_printf(">>");
		else if(token->type == TOKEN_REDIR_HEREDOC)
		ft_printf("<<");
		else if(token->type == TOKEN_PIPE)
		ft_printf("|");
		else if(token->type == TOKEN_EOF)
		ft_printf("END OF FILE");
		token = token->next;
	}
}

int	main(int argc, char **argv, char **envp)
{
	char	*input;
	(void)argc;
	(void)argv;
	(void)envp;
	t_token *token;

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
	}
	//cleanup_shell();
	return (g_exit_status);
}
