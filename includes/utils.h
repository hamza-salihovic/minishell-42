/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 13:27:40 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/29 11:25:58 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILS_H
# define UTILS_H

# include "../libft/libft.h"

//wrapper
void	*w_malloc(size_t size);
void	*w_calloc(size_t count, size_t size);

//remove quotesˇ
void	remove_quotes(char **str_ptr);

//expansion utils
int		is_dollar(char *str);
char	*trimm_expanded_str(const char *str);
bool	is_valid_variable_char(char c);
char	*parse_var_name(char *input);
char	*resolve_special_variable(char *placeholder);
char	*resolve_env_variable(char *placeholder, const char **env);

#endif