#include "../includes/minishell.h"

static void	free_commands_and_debug_print(t_command *cmd)
{
	t_command	*current;
	t_command	*next_cmd;

	if (!cmd)
	{
		printf("DEBUG: free_commands called with NULL pointer\n");
		return;
	}
	printf("\n\n");
	printf("DEBUG: Starting to free command list\n");
	current = cmd;
	while (current)
	{
		printf("DEBUG: Freeing command at %p\n", (void*)current);
		next_cmd = current->next;
		
		if(current->redirects)
		{
			printf("DEBUG: - Freeing redirects at %p\n", (void*)current->redirects);
			free_redir(&current->redirects);
		}
		
		if(current->args)
		{
			printf("DEBUG: - Freeing args array at %p\n", (void*)current->args);
			int j = 0;
			while (current->args[j])
			{
				printf("DEBUG:   - Freeing arg[%d]: '%s' at %p\n", j, current->args[j], (void*)current->args[j]);
				j++;
			}
			free_string_array(current->args);
		}
		
		printf("DEBUG: - Now freeing command struct\n");
		free(current);
		current = next_cmd;
	}
	
	printf("DEBUG: free_commands completed\n");
}

void print_command(t_command *cmd)
{
    int i;

    if (!cmd)
    {
        printf("Command is NULL\n");
        return;
    }

    printf("Command args:\n");
    for (i = 0; cmd->args && cmd->args[i]; i++)
        printf("  Arg[%d]: %s\n", i, cmd->args[i]);

    printf("Redirections:\n");
    t_redir *redir = cmd->redirects;
    while (redir)
    {
        printf("  Type: %d, Filename: %s\n", redir->type, redir->filename);
        redir = redir->next;
    }
}

int main(void)
{
    char *input = "echo hello > file1.txt > file2.txt > file3.txt > file4.txt < foo.txt | cat < input.txt | ls -l > output.txt < input.txt";
    t_token *tokens = parse_input_to_tokens(input);
    t_command *cmd_list;
    t_token *original_tokens = tokens;

    if (!tokens)
    {
        printf("Tokenization failed\n");
        return 1;
    }

    cmd_list = commandlst(&tokens);
    if (!cmd_list)
    {
        printf("Command parsing failed\n");
        free_token_list(&original_tokens);
        return 1;
    }

    printf("Parsed Commands:\n");
    int i = 0;
    t_command *current = cmd_list;
    while (current)  // Iterate through the linked list
    {
        printf("Command[%d]:\n", i++);
        print_command(current);
        current = current->next;
    }

    free_commands_and_debug_print(cmd_list);  // Pass the head pointer directly
    free_token_list(&original_tokens);
    printf("Program completed successfully.\n");
    return (0);
}