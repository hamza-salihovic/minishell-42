/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 16:54:49 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/04 10:43:15 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Prints the current working directory to standard output.
 *
 * This function implements the shell built-in 'pwd' command. It retrieves
 * the absolute pathname of the current working directory using getcwd()
 * and prints it to standard output, followed by a newline character.
 * If getcwd() fails, an error message is printed using custom_perror.
 *
 * @param void Takes no arguments.
 * @return SUCCESS on successful printing of the directory.
 *             Returns ERROR if getcwd() fails.
 */
int	b_pwd(void)
{
	char	*current_dir;

	current_dir = getcwd(NULL, 0);
	if (!current_dir)
		return (custom_perror("pwd", NULL, ERROR));
	ft_putendl_fd(current_dir, STDOUT_FILENO);
	free(current_dir);
	return (SUCCESS);
}

//cmp:
//make -C libft/
//cc src/built-ins/*.c src/built-ins/*/*.c libft/libft.a -o minishell -g
/*
fct:
int main(int i, char **c, char **env)
{
	(void)i;
	char **envc = deep_copy_string_array((const char **)env);
	//b_env(envc);
	int res = b_pwd(&envc);
	//b_env(envc);
	free_pointer_array((void **)envc);
	return (res);
}
*/
