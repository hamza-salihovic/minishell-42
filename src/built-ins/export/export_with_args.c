/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_with_args.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 18:31:42 by vpoka             #+#    #+#             */
/*   Updated: 2025/04/29 19:29:26 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/builtins.h"

static int	overwrite_var(int var_pos, char *arg, char **env)
{
	char	*new_env_str;

	new_env_str = ft_strdup(env[var_pos]);
	if (!new_env_str)
	{
		ft_putstr_fd("minishell: export: memory allocation failed\n",
			STDERR_FILENO);
		return (1);
	}
	free(env[var_pos]);
	// TODO: overwrite string in env[var_pos] with arg
	return (0);
}

static int	add_to_env(char *arg, char ***env_ptr)
{
	// TODO: copy env and expand it by arg
	return (0);
}

int	set_env_var(char *arg, char ***env_ptr)
{
	char	**env;
	int		env_pos;
	char	*var;
	char	*equal;

	env = *env_ptr;
	equal = ft_strchr(arg, '=');
	if (!equal)
		return (0);
	var = ft_substr(arg, 0, (size_t)(equal - arg));
	if (!var)
	{
		ft_putstr_fd("minishell: export: memory allocation failed\n",
			STDERR_FILENO);
		return (1);
	}
	env_pos = get_var_pos(var, (const char **)env);
	if (env_pos >= 0 && overwrite_var(env_pos, arg, env) != 0)
		return (1);
	else if (add_to_env(arg, env_ptr) != 0)
		return (1);
	return (0);
}
