/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 16:54:49 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/04 15:58:26 by vpoka            ###   ########.fr       */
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
	char	*path;
	char	*pwd_var;
	int		result;

	path = getcwd(NULL, 0);
	if (!path)
		return (custom_perror("pwd", NULL, 1));
	printf("%s\n", path);
	pwd_var = ft_strjoin("PWD=", path);
	free(path);
	if (!pwd_var)
		return (std_error("pwd.c/40", MEM_FAIL));
	result = update_env_var(NULL, pwd_var, env_ptr);
	if (result == 0)
		return (0);
	free(pwd_var);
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
	char **envc = duplicate_str_array((const char **)env);
	//b_env(envc);
	int res = b_pwd(&envc);
	//b_env(envc);
	free_ptr_array((void **)envc);
	return (res);
}
*/
