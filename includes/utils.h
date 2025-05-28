/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 13:27:40 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/28 14:55:22 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "minishell.h"

//wrapper
void	*w_malloc(size_t size);
void	*w_calloc(size_t count, size_t size);

//remove quotes
void	remove_quotes(char **str_ptr);

//expansion utils
int		is_dollar(char *str);
bool	is_valid_variable_char(char c);
int		is_re_valid_for_expansion(t_redir *curr_re);
char	*parse_var_name(char *input);