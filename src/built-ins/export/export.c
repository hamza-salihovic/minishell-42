/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 18:50:00 by vpoka             #+#    #+#             */
/*   Updated: 2025/04/26 18:20:28 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/builtins.h"

int	b_export(char **args, char **envp)
{
	int	arg;

	if (!args || !envp)
	return (1);
	arg = 1;
	if (!args[arg])
	{
		print_all(envp);
		return (0);
	}
	//is the input correct?
	//does the wanted variable exits?
	//if yes, overwrite it.
	//otherwise, create a new variable
	//loop through all variables
	return (0);
}
