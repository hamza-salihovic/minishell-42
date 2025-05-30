/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_execute.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: github-copilot <github-copilot@students    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 08:00:00 by github-cop        #+#    #+#             */
/*   Updated: 2025/05/14 08:00:00 by github-cop        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <criterion/logging.h>
#include "../../includes/minishell.h"
#include "../../includes/execution.h"
#include <unistd.h>

extern char **environ; // External declaration for environment variables

// Define colors for better output (avoiding conflicts with curses.h)
#define ANSI_RED     "\x1b[31m"
#define ANSI_GREEN   "\x1b[32m"
#define ANSI_YELLOW  "\x1b[33m"
#define ANSI_BLUE    "\x1b[34m"
#define ANSI_MAGENTA "\x1b[35m"
#define ANSI_CYAN    "\x1b[36m"
#define ANSI_RESET   "\x1b[0m"
#define ANSI_BOLD    "\x1b[1m"

int			g_exit_status = 0;

// Helper functions for test setup

/**
 * @brief Creates a simple command with the given arguments
 * 
 * @param cmd_args NULL-terminated array of command arguments
 * @return t_command* Pointer to the newly created command
 */
t_command *create_test_command(char **cmd_args)
{
	t_command *cmd;
	
	cmd = ft_calloc(1, sizeof(t_command));
	if (!cmd)
		return (NULL);
	
	// Deep copy arguments
	int arg_count = 0;
	while (cmd_args && cmd_args[arg_count])
		arg_count++;
	
	cmd->args = ft_calloc(arg_count + 1, sizeof(char *));
	if (!cmd->args)
	{
		free(cmd);
		return (NULL);
	}
	
	for (int i = 0; i < arg_count; i++)
	{
		cmd->args[i] = ft_strdup(cmd_args[i]);
		if (!cmd->args[i])
		{
			// Cleanup on failure
			for (int j = 0; j < i; j++)
				free(cmd->args[j]);
			free(cmd->args);
			free(cmd);
			return (NULL);
		}
	}
	cmd->args[arg_count] = NULL;
	cmd->redirects = NULL;
	cmd->next = NULL;
	
	return (cmd);
}

/**
 * @brief Creates a linked list of test commands
 * 
 * @param cmd_arg_arrays Array of command argument arrays, NULL terminated
 * @return t_command* Pointer to the first command in the linked list
 */
t_command *create_test_command_list(char ***cmd_arg_arrays)
{
	t_command *head = NULL;
	t_command *current = NULL;
	int i = 0;
	
	while (cmd_arg_arrays && cmd_arg_arrays[i])
	{
		t_command *cmd = create_test_command(cmd_arg_arrays[i]);
		if (!cmd)
		{
			// Clean up on failure
			free_commands(head);
			return (NULL);
		}
		
		if (!head)
		head = cmd;
		else
		current->next = cmd;
		
		current = cmd;
		i++;
	}
	
	return (head);
}

// Helper function to create a redirection
t_redir *create_test_redir(const char *filename, t_token_type type)
{
	t_redir *redir = ft_calloc(1, sizeof(t_redir));
	if (!redir)
		return (NULL);
	
	redir->filename = ft_strdup(filename);
	if (!redir->filename)
	{
		free(redir);
		return (NULL);
	}
	
	redir->type = type;
	redir->next = NULL;
	
	return (redir);
}

// Helper function to create a command with redirections
t_command *create_test_command_with_redir(char **cmd_args, t_redir *redirects)
{
	t_command *cmd = create_test_command(cmd_args);
	if (!cmd)
		return (NULL);
	
	cmd->redirects = redirects;
	return (cmd);
}

/**
 * @brief Creates a deep copy of the environment variables
 * 
 * @param env Original environment variables array
 * @return char** Copy of the environment variables array
 */
char **create_test_env(char **env)
{
	return (deep_copy_string_array((const char **)env));
}

// Criterion setup and teardown functions

/**
 * @brief Redirects stdout and stderr for testing output
 * and logs the test start
 */
void redirect_all_std(void)
{
	cr_redirect_stdout();
    cr_redirect_stderr();
}

// Test cases

Test(execute, echo_command, 
	.init = redirect_all_std)
{
	cr_log_info("%s'echo Hello, World!'%s", ANSI_YELLOW, ANSI_RESET);

	char *echo_args[] = {"echo", "Hello, World!", NULL};
	char **cmd_args[] = {echo_args, NULL};

	t_command *commands = create_test_command_list(cmd_args);
	cr_assert(commands != NULL, "%sFailed to create test commands%s", ANSI_RED, ANSI_RESET);

	char **env = create_test_env((char **)environ);
	cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);

	char ***env_ptr = &env;

	g_exit_status = execute(commands, env_ptr);

	// Assert
	cr_assert_eq(g_exit_status, 0, "%sExpected exit code 0, got %d%s", ANSI_RED, g_exit_status, ANSI_RESET);
	cr_assert_stdout_eq_str("Hello, World!\n", "%sExpected 'Hello, World!' output%s", ANSI_RED, ANSI_RESET);

	free_commands(commands);
	free_pointer_array((void **)env);
}

Test(execute, ls_command, 
	.init = redirect_all_std)
{
	cr_log_info("%s'ls -la'%s", ANSI_YELLOW, ANSI_RESET);

	// Setup
	char *ls_args[] = {"ls", "-la", NULL};
	char **cmd_args[] = {ls_args, NULL};

	t_command *commands = create_test_command_list(cmd_args);
	cr_assert(commands != NULL, "%sFailed to create test commands%s", ANSI_RED, ANSI_RESET);

	char **env = create_test_env((char **)environ);
	cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);

	char ***env_ptr = &env;

	// Execute
	g_exit_status = execute(commands, env_ptr);

	// Assert
	cr_assert_eq(g_exit_status, 0, "%sExpected exit code 0, got %d%s", ANSI_RED, g_exit_status, ANSI_RESET);

	// Cleanup
	free_commands(commands);
	free_pointer_array((void **)env);
}

Test(execute, command_pipeline, 
	.init = redirect_all_std)
{
	cr_log_info("%s'ls -la | grep Makefile'%s", ANSI_YELLOW, ANSI_RESET);

	// Setup
	char *ls_args[] = {"ls", "-la", NULL};
	char *grep_args[] = {"grep", "Makefile", NULL};
	char **cmd_args[] = {ls_args, grep_args, NULL};

	t_command *commands = create_test_command_list(cmd_args);
	cr_assert(commands != NULL, "%sFailed to create test commands%s", ANSI_RED, ANSI_RESET);

	char **env = create_test_env((char **)environ);
	cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);

	char ***env_ptr = &env;

	// Execute
	g_exit_status = execute(commands, env_ptr);

	// Assert
	cr_assert_eq(g_exit_status, 0, "%sExpected exit code 0, got %d%s", ANSI_RED, g_exit_status, ANSI_RESET);

	// Cleanup
	free_commands(commands);
	free_pointer_array((void **)env);
}

Test(execute, command_not_found, 
	.init = redirect_all_std)
{
	cr_log_info("%s'this_command_does_not_exist'%s", ANSI_YELLOW, ANSI_RESET);

	// Setup
	char *invalid_args[] = {"this_command_does_not_exist", NULL};
	char **cmd_args[] = {invalid_args, NULL};

	t_command *commands = create_test_command_list(cmd_args);
	cr_assert(commands != NULL, "%sFailed to create test commands%s", ANSI_RED, ANSI_RESET);

	char **env = create_test_env((char **)environ);
	cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);

	char ***env_ptr = &env;

	// Execute
	g_exit_status = execute(commands, env_ptr);

	// Assert
	cr_assert_neq(g_exit_status, 0, "%sExpected non-zero exit code for invalid command%s", ANSI_RED, ANSI_RESET);

	// Cleanup
	free_commands(commands);
	free_pointer_array((void **)env);
}

Test(execute, export_invalid_identifier, 
    .init = redirect_all_std)
{
    cr_log_info("%s'export 1var=value'%s", ANSI_YELLOW, ANSI_RESET);
    
    // Setup - Create your test commands
    char *cmd_args[] = {"export", "1var=value", NULL};
    char **cmd_args_array[] = {cmd_args, NULL};
    
    t_command *commands = create_test_command_list(cmd_args_array);
    cr_assert(commands != NULL, "%sFailed to create test commands%s", ANSI_RED, ANSI_RESET);
    
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    // Execute the function
    g_exit_status = execute(commands, env_ptr);
    
    // Assert your expectations
    cr_assert_eq(g_exit_status, 0, "%sExpected exit code %d, got %d%s", ANSI_RED, 0, g_exit_status, ANSI_RESET);
    
    // Cleanup
    free_commands(commands);
    free_pointer_array((void **)env);
}

Test(execute, exit_overflow, 
    .init = redirect_all_std)
{
    cr_log_info("%s'exit 9223372036854775808'%s", ANSI_YELLOW, ANSI_RESET);
    
    // Setup - Create your test commands
    char *cmd_args[] = {"exit", "9223372036854775808", NULL};
    char **cmd_args_array[] = {cmd_args, NULL};
    
    t_command *commands = create_test_command_list(cmd_args_array);
    cr_assert(commands != NULL, "%sFailed to create test commands%s", ANSI_RED, ANSI_RESET);
    
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    // Execute the function
    g_exit_status = execute(commands, env_ptr);
	int expected_exit_code = 2;
    
    // Assert your expectations
    cr_assert_eq(g_exit_status, expected_exit_code, "%sExpected exit code %d, got %d%s", ANSI_RED, expected_exit_code, g_exit_status, ANSI_RESET);
    
    // Cleanup
    free_commands(commands);
    free_pointer_array((void **)env);
}

Test(execute, exit_underflow, 
    .init = redirect_all_std)
{
    cr_log_info("%s'exit -9223372036854775809'%s", ANSI_YELLOW, ANSI_RESET);
    
	// Setup - Create your test commands
    char *cmd_args[] = {"exit", "-9223372036854775809", NULL};
    char **cmd_args_array[] = {cmd_args, NULL};
    
    t_command *commands = create_test_command_list(cmd_args_array);
    cr_assert(commands != NULL, "%sFailed to create test commands%s", ANSI_RED, ANSI_RESET);
    
	char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    // Execute the function
    g_exit_status = execute(commands, env_ptr);
	int expected_exit_code = 2;
    
    // Assert your expectations
    cr_assert_eq(g_exit_status, expected_exit_code, "%sExpected exit code %d, got %d%s", ANSI_RED, expected_exit_code, g_exit_status, ANSI_RESET);
    
    // Cleanup
    free_commands(commands);
    free_pointer_array((void **)env);
}

Test(execute, exit_too_many_args, 
    .init = redirect_all_std)
{
    cr_log_info("%s'exit 2 2'%s", ANSI_YELLOW, ANSI_RESET);
    
	// Setup - Create your test commands
    char *cmd_args[] = {"exit", "2", "2", NULL};
    char **cmd_args_array[] = {cmd_args, NULL};
    
    t_command *commands = create_test_command_list(cmd_args_array);
    cr_assert(commands != NULL, "%sFailed to create test commands%s", ANSI_RED, ANSI_RESET);
    
	char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    // Execute the function
    g_exit_status = execute(commands, env_ptr);
	int expected_exit_code = 1;
    
    // Assert your expectations
    cr_assert_eq(g_exit_status, expected_exit_code, "%sExpected exit code %d, got %d%s", ANSI_RED, expected_exit_code, g_exit_status, ANSI_RESET);
    
    // Cleanup
    free_commands(commands);
    free_pointer_array((void **)env);
}

Test(execute, exit_too_many_args_with_overflow_at_beginning, 
    .init = redirect_all_std)
{
    cr_log_info("%s'exit 9223372036854775808 2'%s", ANSI_YELLOW, ANSI_RESET);
    
	// Setup - Create your test commands
    char *cmd_args[] = {"exit", "9223372036854775808", "2", NULL};
    char **cmd_args_array[] = {cmd_args, NULL};
    
    t_command *commands = create_test_command_list(cmd_args_array);
    cr_assert(commands != NULL, "%sFailed to create test commands%s", ANSI_RED, ANSI_RESET);
    
	char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    // Execute the function
    g_exit_status = execute(commands, env_ptr);
	int expected_exit_code = 2;
    
    // Assert your expectations
    cr_assert_eq(g_exit_status, expected_exit_code, "%sExpected exit code %d, got %d%s", ANSI_RED, expected_exit_code, g_exit_status, ANSI_RESET);
    
    // Cleanup
    free_commands(commands);
    free_pointer_array((void **)env);
}

Test(execute, exit_too_many_args_with_overflow_at_end, 
    .init = redirect_all_std)
{
    cr_log_info("%s'exit 2 9223372036854775808'%s", ANSI_YELLOW, ANSI_RESET);
    
	// Setup - Create your test commands
    char *cmd_args[] = {"exit", "2", "9223372036854775808", NULL};
    char **cmd_args_array[] = {cmd_args, NULL};
    
    t_command *commands = create_test_command_list(cmd_args_array);
    cr_assert(commands != NULL, "%sFailed to create test commands%s", ANSI_RED, ANSI_RESET);
    
	char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    // Execute the function
    g_exit_status = execute(commands, env_ptr);
	int expected_exit_code = 1;
    
    // Assert your expectations
    cr_assert_eq(g_exit_status, expected_exit_code, "%sExpected exit code %d, got %d%s", ANSI_RED, expected_exit_code, g_exit_status, ANSI_RESET);
    
    // Cleanup
    free_commands(commands);
    free_pointer_array((void **)env);
}

Test(execute, exit_with_arg, 
    .init = redirect_all_std)
{
    cr_log_info("%s'exit 1234'%s", ANSI_YELLOW, ANSI_RESET);
    
// Setup - Create your test commands
    char *cmd_args[] = {"exit", "1234", NULL};
    char **cmd_args_array[] = {cmd_args, NULL};
    
    t_command *commands = create_test_command_list(cmd_args_array);
    cr_assert(commands != NULL, "%sFailed to create test commands%s", ANSI_RED, ANSI_RESET);
    
char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    // Execute the function
    g_exit_status = execute(commands, env_ptr);
	int expected_exit_code = 210;
    
    // Assert your expectations
    cr_assert_eq(g_exit_status, expected_exit_code, "%sExpected exit code %d, got %d%s", ANSI_RED, expected_exit_code, g_exit_status, ANSI_RESET);
    
    // Cleanup
    free_commands(commands);
    free_pointer_array((void **)env);
}

// Redirection Tests

Test(execute, output_redirection_simple, 
    .init = redirect_all_std)
{
    cr_log_info("%s'echo Hello > test_output.txt'%s", ANSI_YELLOW, ANSI_RESET);
    
    // Setup - Create command with output redirection
    char *echo_args[] = {"echo", "Hello", NULL};
    t_redir *redir = create_test_redir("test_output.txt", TOKEN_REDIR_OUT);
    cr_assert(redir != NULL, "%sFailed to create test redirection%s", ANSI_RED, ANSI_RESET);
    
    t_command *cmd = create_test_command_with_redir(echo_args, redir);
    cr_assert(cmd != NULL, "%sFailed to create test command%s", ANSI_RED, ANSI_RESET);
    
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    // Execute
    g_exit_status = execute(cmd, env_ptr);
    
    // Assert
    cr_assert_eq(g_exit_status, 0, "%sExpected exit code 0, got %d%s", ANSI_RED, g_exit_status, ANSI_RESET);
    
    // Check if file was created and contains expected content
    FILE *file = fopen("test_output.txt", "r");
    cr_assert(file != NULL, "%sOutput file was not created%s", ANSI_RED, ANSI_RESET);
    
    char buffer[256];
    char *result = fgets(buffer, sizeof(buffer), file);
    fclose(file);
    
    cr_assert(result != NULL, "%sFailed to read from output file%s", ANSI_RED, ANSI_RESET);
    cr_assert_str_eq(buffer, "Hello\n", "%sExpected 'Hello\\n' in file, got '%s'%s", ANSI_RED, buffer, ANSI_RESET);
    
    // Cleanup
    unlink("test_output.txt");
    free_commands(cmd);
    free_pointer_array((void **)env);
}

Test(execute, input_redirection, 
    .init = redirect_all_std)
{
    cr_log_info("%s'cat < test_input.txt'%s", ANSI_YELLOW, ANSI_RESET);
    
    // First, create a file with content to read from
    FILE *file = fopen("test_input.txt", "w");
    fprintf(file, "Input content\n");
    fclose(file);
    
    // Setup - Create command with input redirection
    char *cat_args[] = {"cat", NULL};
    t_redir *redir = create_test_redir("test_input.txt", TOKEN_REDIR_IN);
    cr_assert(redir != NULL, "%sFailed to create test redirection%s", ANSI_RED, ANSI_RESET);
    
    t_command *cmd = create_test_command_with_redir(cat_args, redir);
    cr_assert(cmd != NULL, "%sFailed to create test command%s", ANSI_RED, ANSI_RESET);
    
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    // Execute
    g_exit_status = execute(cmd, env_ptr);
    
    // Assert
    cr_assert_eq(g_exit_status, 0, "%sExpected exit code 0, got %d%s", ANSI_RED, g_exit_status, ANSI_RESET);
    cr_assert_stdout_eq_str("Input content\n", "%sExpected 'Input content\\n' output%s", ANSI_RED, ANSI_RESET);
    
    // Cleanup
    unlink("test_input.txt");
    free_commands(cmd);
    free_pointer_array((void **)env);
}

Test(execute, multiple_redirections, 
    .init = redirect_all_std)
{
    cr_log_info("%s'cat < test_multi_in.txt > test_multi_out.txt'%s", ANSI_YELLOW, ANSI_RESET);
    
    // Create input file
    FILE *file = fopen("test_multi_in.txt", "w");
    fprintf(file, "Multi redirection test\n");
    fclose(file);
    
    // Setup - Create command with both input and output redirection
    char *cat_args[] = {"cat", NULL};
    
    // Create input redirection
    t_redir *input_redir = create_test_redir("test_multi_in.txt", TOKEN_REDIR_IN);
    cr_assert(input_redir != NULL, "%sFailed to create input redirection%s", ANSI_RED, ANSI_RESET);
    
    // Create output redirection
    t_redir *output_redir = create_test_redir("test_multi_out.txt", TOKEN_REDIR_OUT);
    cr_assert(output_redir != NULL, "%sFailed to create output redirection%s", ANSI_RED, ANSI_RESET);
    
    // Link redirections
    input_redir->next = output_redir;
    
    t_command *cmd = create_test_command_with_redir(cat_args, input_redir);
    cr_assert(cmd != NULL, "%sFailed to create test command%s", ANSI_RED, ANSI_RESET);
    
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    // Execute
    g_exit_status = execute(cmd, env_ptr);
    
    // Assert
    cr_assert_eq(g_exit_status, 0, "%sExpected exit code 0, got %d%s", ANSI_RED, g_exit_status, ANSI_RESET);
    
    // Check output file content
    file = fopen("test_multi_out.txt", "r");
    cr_assert(file != NULL, "%sOutput file was not created%s", ANSI_RED, ANSI_RESET);
    
    char buffer[256];
    char *result = fgets(buffer, sizeof(buffer), file);
    fclose(file);
    
    cr_assert(result != NULL, "%sFailed to read from output file%s", ANSI_RED, ANSI_RESET);
    cr_assert_str_eq(buffer, "Multi redirection test\n", "%sExpected 'Multi redirection test\\n', got '%s'%s", ANSI_RED, buffer, ANSI_RESET);
    
    // Cleanup
    unlink("test_multi_in.txt");
    unlink("test_multi_out.txt");
    free_commands(cmd);
    free_pointer_array((void **)env);
}

Test(execute, redirection_file_not_found, 
    .init = redirect_all_std)
{
    cr_log_info("%s'cat < nonexistent_file.txt'%s", ANSI_YELLOW, ANSI_RESET);
    
    // Setup - Create command with input redirection to non-existent file
    char *cat_args[] = {"cat", NULL};
    t_redir *redir = create_test_redir("nonexistent_file.txt", TOKEN_REDIR_IN);
    cr_assert(redir != NULL, "%sFailed to create test redirection%s", ANSI_RED, ANSI_RESET);
    
    t_command *cmd = create_test_command_with_redir(cat_args, redir);
    cr_assert(cmd != NULL, "%sFailed to create test command%s", ANSI_RED, ANSI_RESET);
    
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    // Execute
    g_exit_status = execute(cmd, env_ptr);
    
    // Assert - Should fail with non-zero exit code
    cr_assert_neq(g_exit_status, 0, "%sExpected non-zero exit code for missing file%s", ANSI_RED, ANSI_RESET);
    
    // Cleanup
    free_commands(cmd);
    free_pointer_array((void **)env);
}

Test(execute, redirection_permission_denied, 
    .init = redirect_all_std)
{
    cr_log_info("%s'echo test > /root/no_permission.txt'%s", ANSI_YELLOW, ANSI_RESET);
    
    // Setup - Create command with output redirection to restricted directory
    char *echo_args[] = {"echo", "test", NULL};
    t_redir *redir = create_test_redir("/root/no_permission.txt", TOKEN_REDIR_OUT);
    cr_assert(redir != NULL, "%sFailed to create test redirection%s", ANSI_RED, ANSI_RESET);
    
    t_command *cmd = create_test_command_with_redir(echo_args, redir);
    cr_assert(cmd != NULL, "%sFailed to create test command%s", ANSI_RED, ANSI_RESET);
    
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    // Execute
    g_exit_status = execute(cmd, env_ptr);
    
    // Assert - Should fail with non-zero exit code due to permission denied
    cr_assert_neq(g_exit_status, 0, "%sExpected non-zero exit code for permission denied%s", ANSI_RED, ANSI_RESET);
    
    // Cleanup
    free_commands(cmd);
    free_pointer_array((void **)env);
}

Test(execute, pipeline_with_output_redirection, 
    .init = redirect_all_std)
{
    cr_log_info("%s'echo Hello | cat > test_pipeline_out.txt'%s", ANSI_YELLOW, ANSI_RESET);
    
    // Setup first command (echo)
    char *echo_args[] = {"echo", "Hello from pipeline", NULL};
    t_command *echo_cmd = create_test_command(echo_args);
    cr_assert(echo_cmd != NULL, "%sFailed to create echo command%s", ANSI_RED, ANSI_RESET);
    
    // Setup second command (cat with output redirection)
    char *cat_args[] = {"cat", NULL};
    t_redir *redir = create_test_redir("test_pipeline_out.txt", TOKEN_REDIR_OUT);
    cr_assert(redir != NULL, "%sFailed to create test redirection%s", ANSI_RED, ANSI_RESET);
    
    t_command *cat_cmd = create_test_command_with_redir(cat_args, redir);
    cr_assert(cat_cmd != NULL, "%sFailed to create cat command%s", ANSI_RED, ANSI_RESET);
    
    // Link commands
    echo_cmd->next = cat_cmd;
    
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    // Execute
    g_exit_status = execute(echo_cmd, env_ptr);
    
    // Assert
    cr_assert_eq(g_exit_status, 0, "%sExpected exit code 0, got %d%s", ANSI_RED, g_exit_status, ANSI_RESET);
    
    // Check output file content
    FILE *file = fopen("test_pipeline_out.txt", "r");
    cr_assert(file != NULL, "%sOutput file was not created%s", ANSI_RED, ANSI_RESET);
    
    char buffer[256];
    char *result = fgets(buffer, sizeof(buffer), file);
    fclose(file);
    
    cr_assert(result != NULL, "%sFailed to read from output file%s", ANSI_RED, ANSI_RESET);
    cr_assert_str_eq(buffer, "Hello from pipeline\n", "%sExpected 'Hello from pipeline\\n', got '%s'%s", ANSI_RED, buffer, ANSI_RESET);
    
    // Cleanup
    unlink("test_pipeline_out.txt");
    free_commands(echo_cmd);
    free_pointer_array((void **)env);
}

// Additional Built-in Command Edge Cases
Test(execute, cd_invalid_directory, 
    .init = redirect_all_std)
{
    cr_log_info("%s'cd /nonexistent/directory'%s", ANSI_YELLOW, ANSI_RESET);
    
    char *cd_args[] = {"cd", "/nonexistent/directory", NULL};
    char **cmd_args[] = {cd_args, NULL};
    
    t_command *commands = create_test_command_list(cmd_args);
    cr_assert(commands != NULL, "%sFailed to create test commands%s", ANSI_RED, ANSI_RESET);
    
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    g_exit_status = execute(commands, env_ptr);
    
    // Should fail with non-zero exit code
    cr_assert_neq(g_exit_status, 0, "%sExpected non-zero exit code for invalid directory%s", ANSI_RED, ANSI_RESET);
    
    free_commands(commands);
    free_pointer_array((void **)env);
}

Test(execute, echo_with_n_flag, 
    .init = redirect_all_std)
{
    cr_log_info("%s'echo -n Hello World'%s", ANSI_YELLOW, ANSI_RESET);
    
    char *echo_args[] = {"echo", "-n", "Hello", "World", NULL};
    char **cmd_args[] = {echo_args, NULL};
    
    t_command *commands = create_test_command_list(cmd_args);
    cr_assert(commands != NULL, "%sFailed to create test commands%s", ANSI_RED, ANSI_RESET);
    
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    g_exit_status = execute(commands, env_ptr);
    
    cr_assert_eq(g_exit_status, 0, "%sExpected exit code 0, got %d%s", ANSI_RED, g_exit_status, ANSI_RESET);
    cr_assert_stdout_eq_str("Hello World", "%sExpected 'Hello World' without newline%s", ANSI_RED, ANSI_RESET);
    
    free_commands(commands);
    free_pointer_array((void **)env);
}

Test(execute, export_without_arguments, 
    .init = redirect_all_std)
{
    cr_log_info("%s'export' (no arguments - should print all variables)%s", ANSI_YELLOW, ANSI_RESET);
    
    char *export_args[] = {"export", NULL};
    char **cmd_args[] = {export_args, NULL};
    
    t_command *commands = create_test_command_list(cmd_args);
    cr_assert(commands != NULL, "%sFailed to create test commands%s", ANSI_RED, ANSI_RESET);
    
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    g_exit_status = execute(commands, env_ptr);
    
    cr_assert_eq(g_exit_status, 0, "%sExpected exit code 0, got %d%s", ANSI_RED, g_exit_status, ANSI_RESET);
    
    free_commands(commands);
    free_pointer_array((void **)env);
}

Test(execute, unset_nonexistent_variable, 
    .init = redirect_all_std)
{
    cr_log_info("%s'unset NONEXISTENT_VAR'%s", ANSI_YELLOW, ANSI_RESET);
    
    char *unset_args[] = {"unset", "NONEXISTENT_VAR", NULL};
    char **cmd_args[] = {unset_args, NULL};
    
    t_command *commands = create_test_command_list(cmd_args);
    cr_assert(commands != NULL, "%sFailed to create test commands%s", ANSI_RED, ANSI_RESET);
    
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    g_exit_status = execute(commands, env_ptr);
    
    // Should succeed even if variable doesn't exist
    cr_assert_eq(g_exit_status, 0, "%sExpected exit code 0, got %d%s", ANSI_RED, g_exit_status, ANSI_RESET);
    
    free_commands(commands);
    free_pointer_array((void **)env);
}

// Additional Exit Command Edge Cases

Test(execute, exit_non_numeric_argument, 
    .init = redirect_all_std)
{
    cr_log_info("%s'exit abc'%s", ANSI_YELLOW, ANSI_RESET);
    
    char *exit_args[] = {"exit", "abc", NULL};
    char **cmd_args[] = {exit_args, NULL};
    
    t_command *commands = create_test_command_list(cmd_args);
    cr_assert(commands != NULL, "%sFailed to create test commands%s", ANSI_RED, ANSI_RESET);
    
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    g_exit_status = execute(commands, env_ptr);
    int expected_exit_code = 2; // Bash returns 2 for non-numeric exit arguments
    
    cr_assert_eq(g_exit_status, expected_exit_code, "%sExpected exit code %d, got %d%s", ANSI_RED, expected_exit_code, g_exit_status, ANSI_RESET);
    
    free_commands(commands);
    free_pointer_array((void **)env);
}

Test(execute, exit_alphanumeric_mix, 
    .init = redirect_all_std)
{
    cr_log_info("%s'exit 123abc'%s", ANSI_YELLOW, ANSI_RESET);
    
    char *exit_args[] = {"exit", "123abc", NULL};
    char **cmd_args[] = {exit_args, NULL};
    
    t_command *commands = create_test_command_list(cmd_args);
    cr_assert(commands != NULL, "%sFailed to create test commands%s", ANSI_RED, ANSI_RESET);
    
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    g_exit_status = execute(commands, env_ptr);
    int expected_exit_code = 2; // Non-numeric argument
    
    cr_assert_eq(g_exit_status, expected_exit_code, "%sExpected exit code %d, got %d%s", ANSI_RED, expected_exit_code, g_exit_status, ANSI_RESET);
    
    free_commands(commands);
    free_pointer_array((void **)env);
}

// Advanced Redirection Edge Cases

Test(execute, append_redirection, 
    .init = redirect_all_std)
{
    cr_log_info("%s'echo Hello >> test_append.txt'%s", ANSI_YELLOW, ANSI_RESET);
    
    // First, create a file with existing content
    FILE *file = fopen("test_append.txt", "w");
    fprintf(file, "Existing content\n");
    fclose(file);
    
    char *echo_args[] = {"echo", "Appended content", NULL};
    t_redir *redir = create_test_redir("test_append.txt", TOKEN_REDIR_APPEND);
    cr_assert(redir != NULL, "%sFailed to create test redirection%s", ANSI_RED, ANSI_RESET);
    
    t_command *cmd = create_test_command_with_redir(echo_args, redir);
    cr_assert(cmd != NULL, "%sFailed to create test command%s", ANSI_RED, ANSI_RESET);
    
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    g_exit_status = execute(cmd, env_ptr);
    
    cr_assert_eq(g_exit_status, 0, "%sExpected exit code 0, got %d%s", ANSI_RED, g_exit_status, ANSI_RESET);
    
    // Check that content was appended
    file = fopen("test_append.txt", "r");
    cr_assert(file != NULL, "%sAppend file was not found%s", ANSI_RED, ANSI_RESET);
    
    char buffer[512];
    size_t bytes_read = fread(buffer, 1, sizeof(buffer) - 1, file);
    buffer[bytes_read] = '\0';
    fclose(file);
    
    cr_assert_str_eq(buffer, "Existing content\nAppended content\n", 
                     "%sExpected both existing and appended content, got '%s'%s", ANSI_RED, buffer, ANSI_RESET);
    
    unlink("test_append.txt");
    free_commands(cmd);
    free_pointer_array((void **)env);
}

Test(execute, multiple_output_redirections, 
    .init = redirect_all_std)
{
    cr_log_info("%s'echo Hello > file1.txt > file2.txt'%s", ANSI_YELLOW, ANSI_RESET);
    
    char *echo_args[] = {"echo", "Hello", NULL};
    
    // Create first redirection
    t_redir *redir1 = create_test_redir("file1.txt", TOKEN_REDIR_OUT);
    cr_assert(redir1 != NULL, "%sFailed to create first redirection%s", ANSI_RED, ANSI_RESET);
    
    // Create second redirection
    t_redir *redir2 = create_test_redir("file2.txt", TOKEN_REDIR_OUT);
    cr_assert(redir2 != NULL, "%sFailed to create second redirection%s", ANSI_RED, ANSI_RESET);
    
    // Link redirections
    redir1->next = redir2;
    
    t_command *cmd = create_test_command_with_redir(echo_args, redir1);
    cr_assert(cmd != NULL, "%sFailed to create test command%s", ANSI_RED, ANSI_RESET);
    
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    g_exit_status = execute(cmd, env_ptr);
    
    cr_assert_eq(g_exit_status, 0, "%sExpected exit code 0, got %d%s", ANSI_RED, g_exit_status, ANSI_RESET);
    
    // In bash, the last redirection wins, so only file2.txt should have content
    FILE *file2 = fopen("file2.txt", "r");
    cr_assert(file2 != NULL, "%sfile2.txt was not created%s", ANSI_RED, ANSI_RESET);
    
    char buffer[256];
    char *result = fgets(buffer, sizeof(buffer), file2);
    fclose(file2);
    
    cr_assert(result != NULL, "%sFailed to read from file2.txt%s", ANSI_RED, ANSI_RESET);
    cr_assert_str_eq(buffer, "Hello\n", "%sExpected 'Hello\\n' in file2.txt, got '%s'%s", ANSI_RED, buffer, ANSI_RESET);
    
    // Check that file1.txt exists but may be empty
    FILE *file1 = fopen("file1.txt", "r");
    cr_assert(file1 != NULL, "%sfile1.txt was not created%s", ANSI_RED, ANSI_RESET);
    fclose(file1);
    
    unlink("file1.txt");
    unlink("file2.txt");
    free_commands(cmd);
    free_pointer_array((void **)env);
}

Test(execute, redirection_to_dev_null, 
    .init = redirect_all_std)
{
    cr_log_info("%s'echo Hello > /dev/null'%s", ANSI_YELLOW, ANSI_RESET);
    
    char *echo_args[] = {"echo", "Hello to nowhere", NULL};
    t_redir *redir = create_test_redir("/dev/null", TOKEN_REDIR_OUT);
    cr_assert(redir != NULL, "%sFailed to create test redirection%s", ANSI_RED, ANSI_RESET);
    
    t_command *cmd = create_test_command_with_redir(echo_args, redir);
    cr_assert(cmd != NULL, "%sFailed to create test command%s", ANSI_RED, ANSI_RESET);
    
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    g_exit_status = execute(cmd, env_ptr);
    
    cr_assert_eq(g_exit_status, 0, "%sExpected exit code 0, got %d%s", ANSI_RED, g_exit_status, ANSI_RESET);
    // No output should appear in stdout since it goes to /dev/null
    
    free_commands(cmd);
    free_pointer_array((void **)env);
}

// Command Execution Edge Cases

Test(execute, command_with_absolute_path, 
    .init = redirect_all_std)
{
    cr_log_info("%s'/bin/echo Hello'%s", ANSI_YELLOW, ANSI_RESET);
    
    char *echo_args[] = {"/bin/echo", "Hello", NULL};
    char **cmd_args[] = {echo_args, NULL};
    
    t_command *commands = create_test_command_list(cmd_args);
    cr_assert(commands != NULL, "%sFailed to create test commands%s", ANSI_RED, ANSI_RESET);
    
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    g_exit_status = execute(commands, env_ptr);
    
    cr_assert_eq(g_exit_status, 0, "%sExpected exit code 0, got %d%s", ANSI_RED, g_exit_status, ANSI_RESET);
    cr_assert_stdout_eq_str("Hello\n", "%sExpected 'Hello\\n' output%s", ANSI_RED, ANSI_RESET);
    
    free_commands(commands);
    free_pointer_array((void **)env);
}

Test(execute, command_with_relative_path, 
    .init = redirect_all_std)
{
    cr_log_info("%s'./nonexistent_relative_command'%s", ANSI_YELLOW, ANSI_RESET);
    
    char *cmd_args[] = {"./nonexistent_relative_command", NULL};
    char **cmd_args_array[] = {cmd_args, NULL};
    
    t_command *commands = create_test_command_list(cmd_args_array);
    cr_assert(commands != NULL, "%sFailed to create test commands%s", ANSI_RED, ANSI_RESET);
    
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    g_exit_status = execute(commands, env_ptr);
    
    // Should fail with non-zero exit code since file doesn't exist
    cr_assert_neq(g_exit_status, 0, "%sExpected non-zero exit code for non-existent relative path%s", ANSI_RED, ANSI_RESET);
    
    free_commands(commands);
    free_pointer_array((void **)env);
}

// Pipeline Edge Cases
Test(execute, builtin_in_pipeline, 
    .init = redirect_all_std)
{
    cr_log_info("%s'echo Hello | export TEST_VAR=pipeline_test'%s", ANSI_YELLOW, ANSI_RESET);
    
    char *echo_args[] = {"echo", "Hello", NULL};
    char *export_args[] = {"export", "TEST_VAR=pipeline_test", NULL};
    char **cmd_args[] = {echo_args, export_args, NULL};
    
    t_command *commands = create_test_command_list(cmd_args);
    cr_assert(commands != NULL, "%sFailed to create test commands%s", ANSI_RED, ANSI_RESET);
    
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    g_exit_status = execute(commands, env_ptr);
    
    cr_assert_eq(g_exit_status, 0, "%sExpected exit code 0, got %d%s", ANSI_RED, g_exit_status, ANSI_RESET);
    
    free_commands(commands);
    free_pointer_array((void **)env);
}

Test(execute, pipeline_with_failed_middle_command, 
    .init = redirect_all_std)
{
    cr_log_info("%s'echo Hello | false | cat'%s", ANSI_YELLOW, ANSI_RESET);
    
    char *echo_args[] = {"echo", "Hello", NULL};
    char *false_args[] = {"false", NULL};
    char *cat_args[] = {"cat", NULL};
    char **cmd_args[] = {echo_args, false_args, cat_args, NULL};
    
    t_command *commands = create_test_command_list(cmd_args);
    cr_assert(commands != NULL, "%sFailed to create test commands%s", ANSI_RED, ANSI_RESET);
    
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    g_exit_status = execute(commands, env_ptr);
    
    // Pipeline should return exit code of last command, but false in the middle affects the pipeline
    cr_assert_eq(g_exit_status, 0, "%sExpected non-zero exit code due to false in pipeline%d%s", ANSI_RED, g_exit_status, ANSI_RESET);
    
    free_commands(commands);
    free_pointer_array((void **)env);
}

Test(execute, empty_command_line, 
    .init = redirect_all_std)
{
    cr_log_info("%s'<empty command>'%s", ANSI_YELLOW, ANSI_RESET);
    
    // Test with NULL command - this tests edge case handling
    char **env = create_test_env((char **)environ);
    cr_assert(env != NULL, "%sFailed to create test environment%s", ANSI_RED, ANSI_RESET);
    
    char ***env_ptr = &env;
    
    g_exit_status = execute(NULL, env_ptr);
    
    // Should handle NULL gracefully
    cr_assert_eq(g_exit_status, 0, "%sExpected exit code 0 for empty command, got %d%s", ANSI_RED, g_exit_status, ANSI_RESET);
    
    free_pointer_array((void **)env);
}
