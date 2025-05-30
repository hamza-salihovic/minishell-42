/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_builtin.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 13:08:05 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/16 15:07:50 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"
#include <string.h>

static int	builtin(char **args, char **env)
{
	char *cmd_name = args[1];
	char **cmd = args + 1;
	
	if (strcmp(cmd_name, "cd") == 0)
		return (b_cd(cmd, &env));
	else if (strcmp(cmd_name, "echo") == 0)
		return (b_echo(cmd));
	else if (strcmp(cmd_name, "env") == 0)
		return (b_env(env));
	else if (strcmp(cmd_name, "exit") == 0)
		return (b_exit(0, cmd));
	else if (strcmp(cmd_name, "export") == 0)
		return (b_export(cmd, &env));
	else if (strcmp(cmd_name, "pwd") == 0)
		return (b_pwd());
	else if (strcmp(cmd_name, "unset") == 0)
		return (b_unset(cmd, &env));
	return (EXIT_FAILURE);
}

int main(int i, char **c, char **envp)
{
	if (i < 2)
		return (0);
	char **env = deep_copy_string_array((const char **)envp);
	printf("%scommand: %s", "\033[33m", c[1]);
	for(int j = 2; j < i; j++)
		printf(" '%s'", c[j]);
	printf("%s\n", "\033[0m");
	int r = builtin(c, env);
	char *color = r == 0 ? "\033[32m" : "\033[31m";
	printf("%sreturn code: %i%s\n", color, r, "\033[0m");
	free_pointer_array((void **)env);
	return (r);
}
