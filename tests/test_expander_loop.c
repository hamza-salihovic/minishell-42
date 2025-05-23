#include "../includes/minishell.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Helper to create a command node for testing
static t_command *test_create_command(char **args) {
    t_command *cmd = malloc(sizeof(t_command));
    cmd->args = args;
    cmd->redirects = NULL;
    cmd->next = NULL;
    return cmd;
}

static void test_free_command(t_command *cmd) {
    if (!cmd) return;
    if (cmd->args) {
        for (int i = 0; cmd->args[i]; i++)
            free(cmd->args[i]);
        free(cmd->args);
    }
    free(cmd);
}

int main(void) {
    // Setup environment
    const char *env[] = {"USER=hamza", "HOME=/home/hamza", NULL};

    // Setup command: echo $USER "$HOME" '$USER'
    char **args = malloc(4 * sizeof(char *));
    args[0] = strdup("echo");
    args[1] = strdup("$USER");
    args[2] = strdup("\"$HOME\"");
    args[3] = NULL;

    t_command *cmd = test_create_command(args);

    printf("Before expansion:\n");
    for (int i = 0; cmd->args[i]; i++)
        printf("  arg[%d]: %s\n", i, cmd->args[i]);

    expander_loop(cmd, env);

    printf("After expansion:\n");
    for (int i = 0; cmd->args[i]; i++)
        printf("  arg[%d]: %s\n", i, cmd->args[i]);

    test_free_command(cmd);
    return 0;
}
