#include "../includes/minishell.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Global variable needed by expansion_utils.c and signals.c
int g_exit_status = 0;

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

// Helper function to run a test case
static void run_test_case(const char *test_name, char **args, const char **env) {
    t_command *cmd = test_create_command(args);
    
    printf("\n=== %s ===\n", test_name);
    printf("Before expansion:\n");
    for (int i = 0; cmd->args[i]; i++)
        printf("  arg[%d]: %s\n", i, cmd->args[i]);

    expander_loop(cmd, env);

    printf("After expansion:\n");
    for (int i = 0; cmd->args[i]; i++)
        printf("  arg[%d]: %s\n", i, cmd->args[i]);

    test_free_command(cmd);
}

int main(void) {
    // Setup environment
    const char *env[] = {"USER=hamza", "HOME=/home/hamza", NULL};

    // Test Case 1: Basic variable expansion
    char **args1 = malloc(4 * sizeof(char *));
    args1[0] = strdup("echo");
    args1[1] = strdup("$USER");
    args1[2] = strdup("\"$HOME\"");
    args1[3] = NULL;
    run_test_case("Test 1: Basic variable expansion", args1, env);

    // Test Case 2: Single quotes with variable (should NOT expand)
    char **args2 = malloc(3 * sizeof(char *));
    args2[0] = strdup("echo");
    args2[1] = strdup("'This is \"$USER\"'");
    args2[2] = NULL;
    run_test_case("Test 2: Single quotes (no expansion)", args2, env);

    // Test Case 3: Double quotes with variable (should expand)
    char **args3 = malloc(3 * sizeof(char *));
    args3[0] = strdup("echo");
    args3[1] = strdup("\"This is '$USER'\"");
    args3[2] = NULL;
    run_test_case("Test 3: Double quotes (with expansion)", args3, env);

    // Test Case 4: Mixed quotes - single quotes inside double quotes
    char **args4 = malloc(3 * sizeof(char *));
    args4[0] = strdup("echo");
    args4[1] = strdup("\"This is '$USER' and $HOME\"");
    args4[2] = NULL;
    run_test_case("Test 4: Mixed quotes with variables", args4, env);

    return 0;
}
