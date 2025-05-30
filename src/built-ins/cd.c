/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 16:25:11 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/31 00:12:29 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Change the current working directory.
 *
 * Handles the 'cd' built-in command. It expects exactly one argument,
 * which is the path to the directory to change to.
 * Errors are reported for incorrect argument counts or if chdir fails.
 * Updates PWD and OLDPWD environment variables on success.
 *
 * @param args Array of strings where args[0] is "cd" and args[1] is the
 *             target directory path.
 * @param env_ptr Pointer to the environment variables array
 * @return SUCCESS, or ERROR on failure (e.g., invalid arguments,
 *         chdir error)
 */
int	b_cd(char **args, char ***env_ptr)
{
	char	*old_pwd;
	int		updated_var;

	if (!args || !args[0] || !args[1])
		return (std_error("cd", FEW_ARGS));
	if (args[2])
		return (std_error("cd", MANY_ARGS));
	old_pwd = get_pwd_var("OLDPWD=");
	if (!old_pwd)
		return (ERROR);
	if (chdir((const char *)args[1]) != 0)
	{
		free(old_pwd);
		return (custom_perror("cd", args[1], ERROR));
	}
	updated_var = update_env_var("OLDPWD=", old_pwd, env_ptr);
	if (updated_var != SUCCESS)
		return (ERROR);
	return (update_env_var("PWD=", NULL, env_ptr));
}

//cmp:
//make -C libft/
//cc src/built-ins/cd.c src/built-ins/export/*.c 
//src/built-ins/utils/*.c libft/libft.a -o minishell -g
/*
fct:
int main(int i, char **c, char **env)
{
	(void)i;
	char **envc = deep_copy_string_array((const char **)env);
	int res = b_cd(c, &envc);
	free_pointer_array((void **)envc);
	return (res);
}
*/
