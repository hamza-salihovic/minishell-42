/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 10:58:03 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/29 08:45:48 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPANSION_H
# define EXPANSION_H

# include "minishell.h"

typedef struct s_fusion_data
{
	char *fusion;
	char *src;
	char *begin;
	char *placeholder;
	char *value;

} t_fusion_data;

//----------expansion.c----------//
char	*perform_fusion(char *str, char *placeholder,
									char *expanded_value);
char	*parse_var_name(char *input);
char	*update_expanded_str(char *str, char *placeholder, const char **env);
void	expander_loop(t_command *commands, const char **env);

//expansion_cleanup
void	cleanup_string_expansion(char *str, char *placeholder, char *expanded_str);
char	*cleanup_expansion_and_str_return(char *str, char *placeholder, char *expanded_str);

#endif
