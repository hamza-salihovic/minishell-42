/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_command_parser.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 17:55:54 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/07 17:56:09 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

#define GREEN "\033[0;32m"
#define RED "\033[0;31m"
#define RESET "\033[0m"
#define YELLOW "\033[0;33m"
#define BABYBLUE "\033[0;34m"
#define MAGENTA "\033[0;35m"
#define CYAN "\033[0;36m"

static void	free_commands_and_debug_print(t_command *cmd)
{
	t_command	*current;
	t_command	*next_cmd;
	int			j;

	if (!cmd)
	{
		printf("DEBUG: free_commands called with NULL pointer\n");
		return ;
	}
	printf("🧹\n");
	printf("DEBUG: Starting to free command list\n");
	current = cmd;
	while (current)
	{
		printf("DEBUG: Freeing command at %p\n", (void *)current);
		next_cmd = current->next;
		if (current->redirects)
		{
			printf("DEBUG: - Freeing redirects at %p\n",
					(void *)current->redirects);
			free_redir(&current->redirects);
		}
		if (current->args)
		{
			printf("DEBUG: - Freeing args array at %p\n",
					(void *)current->args);
			j = 0;
			while (current->args[j])
			{
				printf("DEBUG:   - Freeing arg[%d]: '%s' at %p\n", j,
						current->args[j], (void *)current->args[j]);
				j++;
			}
			free_string_array(current->args);
		}
		printf("DEBUG: - Now freeing command struct\n");
		free(current);
		current = next_cmd;
	}
	printf("DEBUG: free_commands completed\n\n");
}

void	print_command(t_command *cmd)
{
	int		i;
	t_redir	*redir;

	if (!cmd)
	{
		printf("Command is NULL\n");
		return ;
	}
	printf("%sCommand args:\n%s", BABYBLUE, RESET);
	for (i = 0; cmd->args && cmd->args[i]; i++)
		printf("  Arg[%d]: %s\n", i, cmd->args[i]);
	printf("%sRedirections:\n%s", MAGENTA, RESET);
	redir = cmd->redirects;
	while (redir)
	{
		printf("  Type: %d, Filename: %s\n", redir->type, redir->filename);
		redir = redir->next;
	}
}

void	print_line(char *str)
{
	int	i;

	i = 0;
	i = ft_strlen(str) + 8;
	while (i-- >= 0)
		ft_printf("-");
	ft_printf("\n");
}

int	main(void)
{
	char *input = "echo hello > file1.txt > file2.txt > file3.txt";
	t_token *tokens = parse_input_to_tokens(input);
	t_command *cmd_list;
	t_token *original_tokens = tokens;
	printf("\n\n");
	print_line(input);
	printf("Input: '%s'\n\n", input);

	if (!tokens)
	{
		printf("Tokenization failed ❌\n");
		return (1);
	}

	cmd_list = create_commandlst(&tokens);
	if (!cmd_list)
	{
		printf("Command parsing failed ❌\n");
		free_token_list(&original_tokens);
		return (1);
	}

	printf("Parsed Commands:\n\n");
	int i = 0;
	t_command *current = cmd_list;
	while (current) // Iterate through the linked list
	{
		printf("%sCommand[%d]:%s\n↴\n", GREEN, i++, RESET);
		print_command(current);
		current = current->next;
		printf("\n");
	}

	free_commands_and_debug_print(cmd_list); // Pass the head pointer directly
	free_token_list(&original_tokens);
	printf("Program completed successfully. ✅\n");
	print_line(input);
	return (0);
}