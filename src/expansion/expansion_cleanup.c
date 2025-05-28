/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_cleanup.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 16:53:00 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/28 17:02:24 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	cleanup_string_expansion(char *str, char *placeholder, char *expanded_str)
{
	if (str)
		free(str);
	if (placeholder)
		free(placeholder);
	if (expanded_str)
		free(expanded_str);
}

char	*cleanup_expansion_and_str_return(char *str, char *placeholder, char *expanded_str)
{
	cleanup_string_expansion(NULL, placeholder, expanded_str);
	return (str);
}