/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 14:10:46 by vpoka             #+#    #+#             */
/*   Updated: 2025/04/17 18:59:26 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"


int	b_exit(int interactive, char **args)
{
	char	exit_code;
	int		char_pos;

	if (!args)
		return (1);
	exit_code = 0;
	if (interactive)
		ft_putstr_fd("exit\n", STDERR_FILENO); // print in stderr not stdout and don't print if in non-interactive mode
	if (*args && args[1])
	{
		char_pos = 0;
		while (ft_isdigit((int)args[1][char_pos]))
			char_pos++;
		if ((char)args[1][char_pos] != '\0')
			return (2); // if there is a non numeric character in the first argument it returns exit code 2 and exits.
		else if (args[2])
			return (1); // if there are 2 arguments for this command it returns exit code 1 and does not exit the shell.
		else
			exit_code = ft_atoi((const char *)args[1]);
	}
	return ((int)exit_code);
}
