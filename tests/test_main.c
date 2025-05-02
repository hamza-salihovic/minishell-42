#include "../includes/minishell.h"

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
    char *input = "echo hello > file.txt | cat < input.txt | ls -l > output.txt < input.txt";
    t_token *tokens = parse_input_to_tokens(input);
    t_command *cmd_list;  // Changed from t_command** to t_command*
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

    free_commands(cmd_list);  // Pass the head pointer directly
    free_token_list(&original_tokens);
    return 0;
}