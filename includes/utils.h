/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 13:27:40 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/24 10:47:50 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILS_H
# define UTILS_H

# include <stdbool.h>

struct	s_command;

// remove quotes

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

int		read_input(char **input_ptr);
int		parse_input(char **in_ptr, struct s_command **cmds_ptr,
			const char **env_copy);
int		execute_commands(struct s_command *cmds, char ***env_ptr);
void	exit_minishell(void);

// signals

typedef enum e_signal_handler_types
{
	SIG_DEFAULT,
	SIG_MAIN,
	SIG_HEREDOC,
	SIG_IGNORE
}		t_signal_handler_types;

int		set_signals(int sig_type);

// array manipulating functions

int		count_array_elements(const void **array);
void	free_pointer_array(void **array);
char	**deep_copy_string_array(const char **array);

// environment variables helpers

int		env_var_pos(char *var, const char **env);
char	*get_env_var_value(char *var, const char **env);
char	*get_cwd(const char **env);
int		update_env_var(char *var, char *var_value, char ***env_ptr);

// error message printers

typedef enum e_errors
{
	// failed memory allocation
	MEM_FAIL,
	// too many arguments
	MANY_ARGS,
	// too few arguments
	FEW_ARGS
}		t_errors;

void	std_error(char *location, int error);
void	custom_error(char *location, char *error_msg);
void	custom_perror(char *location, char *custom_str);

// Memory management

t_list	**get_list_head(void);
void	*track(void *ptr);
void	w_free(void *ptr_to_free);
char	*w_readline(int sig_type);

// exit code management

int		get_exit_status(void);
void	set_exit_status(int new_exit_code);

#endif
