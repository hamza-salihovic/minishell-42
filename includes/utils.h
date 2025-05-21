/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 13:27:40 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/20 19:25:25 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "minishell.h"

void	*w_malloc(size_t size);
void	*w_calloc(size_t count, size_t size);
bool	is_valid_variable_char(char c);