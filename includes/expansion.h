/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 10:58:03 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/28 14:36:12 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPANSION_H
# define EXPANSION_H

# include "minishell.h"

//----------expansion.c----------//

//int	expand(t_command *commands);
char	*fusion_str(char *src, char *placeholder, char *value);
char	*parse_var_name(char *input);
char	*update_expanded_str(char *str, char *placeholder, const char **env);
void	expander_loop(t_command *commands, const char **env);

//expansion utils
int	is_dollar(char *str);
int	is_re_valid_for_expansion(t_redir *curr_re);

#endif
