/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 16:20:52 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/31 00:12:33 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Appends a new argument to a string with space separation
 * 
 * This function either initializes a new string if the target is empty or
 * appends a new argument to an existing string with a space between them.
 * It manages memory allocation and deallocation internally.
 * 
 * @param output_buffer Pointer to the string where the
 * new argument will be appended
 * @param new_arg The string to append
 * @return SUCCESS, or ERROR on failure
 * @note Deallocates the original string during concatenation
 */
static int	concat_with_space(char **output_buffer, char *new_arg)
{
	char	*joined_string;

	if (!*output_buffer)
	{
		*output_buffer = ft_calloc(1, 1);
		if (!*output_buffer)
			return (std_error("echo.c/36", MEM_FAIL));
	}
	else
	{
		joined_string = ft_strjoin(*output_buffer, " ");
		free(*output_buffer);
		if (!joined_string)
			return (std_error("echo.c/43", MEM_FAIL));
		*output_buffer = joined_string;
	}
	joined_string = ft_strjoin(*output_buffer, new_arg);
	free(*output_buffer);
	if (!joined_string)
		return (std_error("echo.c/49", MEM_FAIL));
	*output_buffer = joined_string;
	return (SUCCESS);
}

/**
 * @brief Built-in echo command implementation
 * 
 * Simulates the behavior of the shell's echo command. Outputs the given
 * arguments to stdout and appends a newline character unless the -n flag
 * is provided. Arguments are space-separated in the output.
 * 
 * @param args Array of strings containing command and its arguments
 * @return SUCCESS, or ERROR on failure
 * @note Expects args[0] to be the command name "echo"
 * @note Supports the -n flag to suppress the trailing newline
 */
int	b_echo(char **args)
{
	char	*output_string;
	int		print_newline;
	int		current_arg_pos;

	if (!args || !args[0])
		return (std_error("echo", FEW_ARGS));
	print_newline = 1;
	if (args[1] && ft_strncmp("-n", args[1], 3) == 0)
		print_newline = 0;
	current_arg_pos = 2 - print_newline;
	output_string = NULL;
	while (args[current_arg_pos])
	{
		if (concat_with_space(&output_string, args[current_arg_pos]) == ERROR)
			return (ERROR);
		current_arg_pos++;
	}
	if (output_string)
	{
		ft_putstr_fd(output_string, STDOUT_FILENO);
		free(output_string);
	}
	if (print_newline)
		ft_putchar_fd('\n', STDOUT_FILENO);
	return (SUCCESS);
}

//cmp:
//make -C libft/
//cc src/built-ins/*.c src/built-ins/*/*.c libft/libft.a -o minishell -g
/*
fct:
int main(int i, char **c)
{
	(void)i;
	int res = b_echo(c);
	return (res);
}
*/
