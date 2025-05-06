/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_token_parser.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 17:40:55 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/06 19:18:57 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

#define GREEN "\033[0;32m"
#define RED "\033[0;31m"
#define CYAN "\033[0;36m"
#define RESET "\033[0m"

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
	ft_printf(": %s\n", token->value);
}

void print_line()
{
    int i = 100;
	ft_printf("\n");
    while (i-- >= 0)
        ft_printf("-");
    ft_printf("\n");
}

void	run_test(const char *input, const char *description)
{
	t_token	*tokens;
	t_token	*current;

	static int	test_num = 0;
	print_line();
	ft_printf("\n%sTest %d: %s%s\n", GREEN, ++test_num, description, RESET);
	ft_printf("Input: %s%s%s\n", CYAN, input, RESET);
	tokens = parse_input_to_tokens(input);
	if (!tokens)
	{
		ft_printf("%s  ERROR: Tokenization failed%s\n", RED, RESET);
		print_line();
		return ;
	}
	ft_printf("Tokens:\n");
	current = tokens;
	while (current)
	{
		print_token(current);
		current = current->next;
	}
	print_line();
	free_token_list(&tokens);
}

int	main(void)
{
	// Basic commands
	run_test("ls -l", "Simple command with flag");
	run_test("echo hello world", "Command with multiple args");
	// Quotes
	run_test("echo 'hello world'", "Single quoted string");
	run_test("echo \"hello $USER\"", "Double quoted string with var");
	// Redirections
	run_test("cat > file.txt", "Output redirection");
	run_test("sort < input.txt", "Input redirection");
	run_test("ls >> log.txt", "Append redirection");
	run_test("cat << EOF", "Here document");
	// Pipes
	run_test("ls | grep .c", "Simple pipe");
	run_test("cat file.txt | sort | uniq", "Multiple pipes");
	// Edge cases
	run_test("", "Empty input");
	run_test("   ", "Whitespace only");
	run_test("echo 'unclosed quote", "Unclosed quote (should error)");
	run_test("ls >out.txt", "Redirection without space");
	run_test("echo \'hello\'world", "Single quoted string without space");
	run_test("echo \'hello world\'", "Single quoted string with space");
	run_test("echo \"hello\"'world'", "Mixed quoted string");
	run_test("echo \"hello\"'worldfoo", "Mixed quoted string with space and open quote (should error)");
	run_test("echo \"hello world\"'foo'", "Mixed quoted string with space");
	run_test("echo \"hello world\" 'foo'", "Mixed quoted string with space in between");
	run_test("echo \"hello world\"                   'foo'", "Mixed quoted string with many spaces in between");
	run_test("echo \"hello\"world", "Double quoted string without space");
	run_test("echo \"hello world\"", "Double quoted string with space");
	run_test("echo hello > file1.txt > file2.txt > file3.txt > file4.txt < foo.txt | cat < input.txt | ls -l > output.txt < input.txt", "Complex command with multiple redirections and pipes");
	print_line();
	return (0);
}
