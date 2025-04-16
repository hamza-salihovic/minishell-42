/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 16:57:14 by hasaliho          #+#    #+#             */
/*   Updated: 2025/04/16 17:57:23 by hasaliho         ###   ########.fr       */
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

void	main_cleanup(char *in, t_token **token)
{
	if (in)
		free(in);
	free_token_list(token);
}

int	main(int argc, char **argv, char **envp)
{
	char	*input;
	t_token	*token;

	(void)argc;
	(void)argv;
	(void)envp;
	token = NULL;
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
		main_cleanup(input, &token);
	}
	return (free_token_list(&token), g_exit_status);
}
