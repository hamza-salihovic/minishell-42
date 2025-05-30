/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 14:03:40 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/29 19:11:25 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTION_H
# define EXECUTION_H

# include "minishell.h"

# define PIPE_READ 0
# define PIPE_WRITE 1

# define HEREDOC_CONTINUE 2

//---------------------------STRUCTS---------------------------//

typedef enum e_builtin_command_type
{
	B_CD = 1,
	B_ECHO,
	B_ENV,
	B_EXIT,
	B_EXPORT,
	B_PWD,
	B_UNSET
}				t_builtin_command_type;

typedef struct s_executor
{
	// the command stuct
	t_command	*commands;
	// allocated int array for pipe fds
	int			**pipes;
	// allocated int arrayfor process ids
	pid_t		*pids;
	// amount of commands in command struct
	int			cmd_count;
	// which command is currently being executed
	int			cmd_index;
	// array of heredoc file-names in order
	char		**heredoc_filename;
	// integer indicating which heredoc name to use (start at 0)
	int			heredoc_index;
	// integer representing exit code of last command
	int			last_exit;
	// pointer to the environment array
	char		***env_ptr;
}				t_executor;

//---------------------------FILES---------------------------//
//----------execution.c----------//

int				execute(int last_exit, t_command *commands, char ***env_ptr);

//----------execute_commands.c----------//

int				execute_builtin(char **command, t_executor *exec);
pid_t			execute_command(t_command *command, t_executor *exec);

//----------execute_single_builtin.c----------//

int				execute_single_builtin(t_command *command, t_executor *exec);

//----------pipes.c----------//

int				close_pipes(int **pipes);
int				create_pipes(int ***pipes_ptr, t_command *commands);

//----------redirections.c----------//

int				process_redirects(t_command *command, t_executor *exec);

//----------heredoc_core.c----------//

int				heredoc(char **file_name_ptr, char **delimiter);

//----------heredoc_setup.c----------//

int				next_heredoc_redirect(t_command *command, t_redir *redirect);
int				count_heredocs(t_command *command);
char			**setup_heredocs(t_command *command);

//----------heredoc_utils.c----------//

char			*expand_str(char *str);
int				handle_heredoc_signals(char *delimiter, char *input);
bool			has_quotes(char *str);
int				heredoc_cleanup(char ***file_names_ptr);

//----------heredoc_filename_generator.c----------//

char			*generate_unique_heredoc_filename(void);

//----------quote_processor.c----------//

void			remove_quotes(char **delim_ptr);

//----------cmd_path_resolver.c----------//

char			*get_cmd_path(char **command, char **env);

//----------utils.c----------//

int				is_builtin(char **command);
bool			single_exit_command(t_command *commands);
int				better_close(int *fd);
int				count_commands(t_command *commands);
t_redir			*get_current_redirects(t_executor *exec);

//----------cleanup.c----------//

void			exit_child(int exit_code, t_command *command, t_executor *exec);
int				wait_for_child_processes(int *pids, int pid_count);
int				cleanup_execution(int error, t_executor *exec);

#endif