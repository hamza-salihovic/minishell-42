/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   char_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/12 19:43:18 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/28 13:42:21 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

bool	is_operator(char c)
{
	return ((c == '|' || c == '<' || c == '>'));
}

bool	is_quote(char c)
{
	return (c == '\"' || c == '\'');
}

bool	is_space(char c)
{
	return (c == ' ' || c == '\t' || c == '\n'
		|| c == '\r' || c == '\f' || c == '\v');
}

bool	is_space_quote_operator(char c)
{
	return (is_operator(c) || is_quote(c) || is_space(c));
}

bool	is_valid_variable_char(char c)
{
	return (ft_isalnum(c) || c == '_');
}
