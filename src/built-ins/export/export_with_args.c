/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_with_args.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 18:31:42 by vpoka             #+#    #+#             */
/*   Updated: 2025/04/30 14:50:49 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/builtins.h"

static int	overwrite_var(int var_pos, char *arg, char **env)
{
	char	*new_env_str;

	new_env_str = ft_strdup(arg);
	if (!new_env_str)
		//TODO: err msg return
	free(env[var_pos]);
	env[var_pos] = new_env_str;
	return (0);
}

static int	add_to_env(char *arg, char ***env_ptr)
{
	char	**new_env;
	int		str_index;

	new_env = ft_calloc((get_array_length((const void **)*env_ptr) + 2),
			sizeof(char *));
	if (!new_env)
		//TODO: err msg return
	str_index = 0;
	while (*env_ptr[str_index])
	{
		new_env[str_index] = ft_strdup(*env_ptr[str_index]);
		if (!new_env[str_index])
		{
			free_ptr_array((void **)new_env);
			//TODO: err msg return
		}
		str_index++;
	}
	new_env[str_index] = ft_strdup((const char *)arg);
	if (!env_ptr[str_index])
		//TODO: err msg return
	new_env[str_index + 1] = NULL;
	free_ptr_array(*env_ptr);
	*env_ptr = new_env;
	return (0);
}

int	set_env_var(char *arg, char ***env_ptr)
{
	int		env_pos;
	char	*var;
	char	*equal;

	equal = ft_strchr(arg, '=');
	if (!equal)
		return (0);
	var = ft_substr(arg, 0, (size_t)(equal - arg));
	if (!var)
		//TODO: err msg return
	env_pos = get_var_pos(var, (const char **)*env_ptr);
	if (env_pos >= 0 && overwrite_var(env_pos, arg, *env_ptr) != 0)
		return (1);
	else if (add_to_env(arg, env_ptr) != 0)
		return (1);
	return (0);
}
