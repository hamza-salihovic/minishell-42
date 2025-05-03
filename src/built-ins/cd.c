/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 16:25:11 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/03 18:52:56 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/builtins.h"

/**
 * @brief Creates a formatted environment variable string with current working directory.
 *
 * Retrieves the current working directory using getcwd() and concatenates it with 
 * the provided variable prefix (like "PWD=" or "OLDPWD="). Handles memory allocation
 * and error reporting.
 *
 * @param set_var The prefix string for the environment variable (e.g., "PWD=")
 * @return Newly allocated string with the format "set_var + current directory path",
 *         or NULL on error
 */
static char	*get_pwd_var(char *set_var)
{
	char	*pwd_var;
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (!cwd)
		return (custom_perror("cd", NULL, 1), NULL);
	pwd_var = ft_strjoin(set_var, cwd);
	free(cwd);
	if (!pwd_var)
		return (std_error("cd: cd.c/26", MEM_FAIL), NULL);
	return (pwd_var);
}

/**
 * @brief Updates an environment variable to a new value.
 *
 * Creates an argument array for the export built-in to update an environment variable
 * with the provided value. If no value is provided, it calls get_pwd_var to generate
 * one based on the current working directory. Handles memory allocation and properly
 * frees resources.
 *
 * @param set_var The environment variable name with equals sign (e.g., "PWD=")
 * @param pwd_var Preformatted environment variable string or NULL
 * @param env_ptr Pointer to the environment variables array
 * @return 0 on success, non-zero on failure
 */
static int	update_env_var(char *set_var, char *pwd_var, char ***env_ptr)
{
	char	**pwd;
	int		export_res;

	pwd = ft_calloc(3, sizeof(char *));
	if (!pwd)
		return (std_error("cd: cd.c/36", MEM_FAIL));
	pwd[0] = ft_strdup("export");
	if (!pwd[0])
	{
		free(pwd);
		return (std_error("cd: cd.c/41", MEM_FAIL));
	}
	pwd[1] = pwd_var;
	if (!pwd[1])
		pwd[1] = get_pwd_var(set_var);
	if (!pwd[1])
		return (free_ptr_array((void **)pwd), 1);
	export_res = b_export(pwd, env_ptr);
	free_ptr_array((void **)pwd);
	return (export_res);
}

/**
 * @brief Change the current working directory.
 *
 * Handles the 'cd' built-in command. It expects exactly one argument,
 * which is the path to the directory to change to.
 * Errors are reported for incorrect argument counts or if chdir fails.
 *
 * @param args Array of strings where args[0] is "cd" and args[1] is the
 *             target directory path.
 * @param env_ptr Pointer to the environment variables array
 * @return 0 on success, non-zero on failure (e.g., invalid arguments,
 *         chdir error).
 */
int	b_cd(char **args, char ***env_ptr)
{
	char	*old_pwd;
	int		result;

	if (!args || !args[0] || !args[1])
		return (std_error("cd", FEW_ARGS));
	if (args[2])
		return (std_error("cd", MANY_ARGS));
	old_pwd = get_pwd_var("OLDPWD=");
	if (!old_pwd)
		return (1);
	if (chdir((const char *)args[1]) != 0)
	{
		free(old_pwd);
		return (custom_perror("cd", args[1], 1));
	}
	result = update_env_var("OLDPWD=", old_pwd, env_ptr);
	if (result != 0)
		return (1);
	return (update_env_var("PWD=", NULL, env_ptr));
}

//cmp:
//make -C libft/
//cc src/built-ins/cd.c src/built-ins/export/*.c src/built-ins/utils/*.c libft/libft.a -o minishell -g
/*
fct:
int main(int i, char **c, char **env)
{
	(void)i;
	char **envc = duplicate_str_array((const char **)env);
	int res = b_cd(c, &envc);
	free_ptr_array((void **)envc);
	return (res);
}
*/
