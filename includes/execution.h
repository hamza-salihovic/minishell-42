/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 14:03:40 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/24 10:48:14 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTION_H
# define EXECUTION_H

//---------------------------ENUMS---------------------------//

# define PIPE_READ 0
# define PIPE_WRITE 1

typedef enum e_builtin_command_type
{
	B_CD = 1,
	B_ECHO,
	B_ENV,
	B_EXIT,
	B_EXPORT,
	B_PWD,
	B_UNSET
}						t_builtin_command_type;

//---------------------------STRUCTS---------------------------//

struct	s_command;
struct	s_redir;

typedef struct s_executor
{
	// the command stuct
	struct s_command	*commands;
	// allocated int array for pipe fds
	int					**pipes;
	// allocated int arrayfor process ids
	pid_t				*pids;
	// amount of commands in command struct
	int					cmd_count;
	// which command is currently being executed
	int					cmd_index;
	// array of heredoc file-names in order
	char				**heredoc_filename;
	// integer indicating which heredoc name to use (start at 0)
	int					heredoc_index;
	// pointer to the environment array
	char				***env_ptr;
}						t_executor;

//---------------------------FILES---------------------------//
//----------execution.c----------//

int						execute(struct s_command *commands, char ***env_ptr);

//----------execute_commands.c----------//

int						execute_builtin(char **command, t_executor *exec);
pid_t					execute_command(struct s_command *command,
							t_executor *exec);

//----------execute_single_builtin.c----------//

int						execute_single_builtin(struct s_command *command,
							t_executor *exec);

//----------pipes.c----------//

int						close_pipes(int **pipes);
int						create_pipes(int ***pipes_ptr,
							struct s_command *commands);

//----------redirections.c----------//

int						process_redirects(struct s_command *command,
							t_executor *exec);

//----------redir_file_handlers.c----------//

bool					is_invalid_redir(struct s_redir *redirect);
int						open_redir_file(struct s_redir *redirects,
							t_executor *exec);

//----------cmd_path_resolver.c----------//

int						get_cmd_path(char **path, char **command, char **env);

//----------cmd_path_utils.c----------//

char					*build_command_path(char *dir, char *cmd_name);
bool					is_path_dir(char *command);
int						get_error_code(char *command);
int						check_working_directory(char **cmd_path, char *command);

//----------utils.c----------//

int						is_builtin(char **command);
bool					single_exit_command(struct s_command *commands);
int						better_close(int *fd);
int						count_commands(struct s_command *commands);
struct s_redir			*get_current_redirects(t_executor *exec);

//----------cleanup.c----------//

void					exit_child(int exit_code);
int						wait_for_child_processes(int *pids, int pid_count);
int						cleanup_execution(int error, t_executor *exec);

#endif
