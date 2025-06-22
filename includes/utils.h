/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 13:27:40 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/17 12:51:33 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILS_H
# define UTILS_H

# include "../libft/libft.h"

struct s_command;

// wrapper

void	*w_malloc(size_t size);
void	*w_calloc(size_t count, size_t size);

// remove quotesˇ

void	remove_quotes(char **str_ptr);

// expansion utils

int		is_dollar(char *str);
char	*trimm_expanded_str(const char *str);
bool	is_valid_variable_char(char c);
char	*parse_var_name(char *input);
char	*resolve_special_variable(char *placeholder);
char	*resolve_env_variable(char *placeholder, const char **env);

// environment setup

int		setup_environment(char **env, char ***env_ptr);
int		set_shlvl(char ***env_ptr);
int		set_shell(char ***env_ptr);
int		set_pwd(char ***env_ptr);
int		set_path(char ***env_ptr);

// main_helpers

char	*w_readline(bool heredoc);
int		read_input(char **input_ptr);
int		parse_input(char **in_ptr, struct s_command **cmds_ptr,
			const char **env_copy);
int		execute_commands(int *last_exit, struct s_command *cmds,
			char ***env_ptr);
void	exit_minishell(int last_exit, struct s_command **cmds_ptr,
			char ***env_ptr);

#endif
