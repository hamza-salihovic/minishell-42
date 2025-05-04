/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 16:54:49 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/04 21:26:58 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/builtins.h"

/**
 * @brief Prints the current working directory to standard output.
 *
 * This function implements the shell built-in 'pwd' command. It retrieves
 * the absolute pathname of the current working directory using getcwd()
 * and prints it to standard output, followed by a newline character.
 * If getcwd() fails, an error message is printed using custom_perror.
 *
 * @param void Takes no arguments.
 * @return int Returns 0 on successful printing of the directory.
 *             Returns 1 if getcwd() fails.
 */
int	b_pwd(char ***env_ptr)
{
	char	*current_dir;
	char	*pwd_env_string;
	int		update_status;

	current_dir = getcwd(NULL, 0);
	if (!current_dir)
		return (custom_perror("pwd", NULL, 1));
	printf("%s\n", current_dir);
	pwd_env_string = ft_strjoin("PWD=", current_dir);
	free(current_dir);
	if (!pwd_env_string)
		return (std_error("pwd.c/40", MEM_FAIL));
	update_status = update_env_var(NULL, pwd_env_string, env_ptr);
	if (update_status == 0)
		return (0);
	free(pwd_env_string);
	return (1);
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
