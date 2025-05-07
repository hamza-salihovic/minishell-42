/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 16:59:55 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/07 11:41:53 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

// perror (uses stderr for output)
# include <stdio.h>
// System data types
# include <sys/types.h>
// readline, add_history
# include <readline/readline.h>
// rl_clear_history, rl_on_new_line, rl_replace_line, rl_redisplay
# include <readline/history.h>
// For file status and metadata functions: stat, lstat, fstat
# include <sys/stat.h>
// For directory handling functions: opendir, readdir, closedir
# include <dirent.h>
// strerror
# include <string.h>
// errno (for perror context)
# include <errno.h>
// For process control functions: wait, waitpid, wait3, wait4
# include <sys/wait.h>
// For signal handling: signal, sigaction, sigemptyset, sigaddset, kill
# include <signal.h>
// For terminal I/O control: tcsetattr, tcgetattr
# include <termios.h>
// For terminal capability handling (termcap library): tgetent, 
// tgetflag, tgetnum, tgetstr, tgoto, tputs
# include <curses.h>
// For I/O control: ioctl
# include <sys/ioctl.h>
// For file operations with open flags: open, unlink, O_RDONLY,
// O_WRONLY, O_CREAT
# include <fcntl.h>

# include "../libft/libft.h"

#include <sys/types.h>				// System data types									pid_t, size_t
#include <readline/readline.h>		// 														readline, add_history
#include <readline/history.h>		// 														rl_clear_history, rl_on_new_line, rl_replace_line, rl_redisplay
#include <sys/stat.h>				// For file status and metadata functions				stat, lstat, fstat
#include <dirent.h>					// For directory handling functions						opendir, readdir, closedir
#include <string.h>					// 														strerror
#include <errno.h>					// 														errno (for perror context)
#include <stdio.h>					// 														perror (uses stderr for output)
#include <sys/wait.h>				// For process control functions						wait, waitpid, wait3, wait4
#include <signal.h>					// For signal handling									signal, sigaction, sigemptyset, sigaddset, kill
#include <termios.h>				// For terminal I/O control								tcsetattr, tcgetattr
#include <curses.h>					// For terminal capability handling (termcap library)	tgetent, tgetflag, tgetnum, tgetstr, tgoto, tputs
#include <sys/ioctl.h>				// For I/O control										ioctl
#include <fcntl.h>					// For file operations with open flags					open, unlink, O_RDONLY, O_WRONLY, O_CREAT

# define SUCCESS 0
# define ERROR 1

typedef enum e_token_type
{
	// Empty
	TOKEN_NONE,
	// General words (commands, args, filenames)
	TOKEN_WORD,
	// |
	TOKEN_PIPE,
	// <
	TOKEN_REDIR_IN,
	// >
	TOKEN_REDIR_OUT,
	// >>
	TOKEN_REDIR_APPEND,
	// <<
	TOKEN_REDIR_HEREDOC,
	// Represents the end of the input string
	TOKEN_EOF
}					t_token_type;

typedef struct s_redir
{
	// Target file (or heredoc content)
	char			*filename;
	// Redirection type
	t_token_type	type;
	// points to the next redir or NULL
	struct s_redir	*next;
}					t_redir;

typedef struct s_command
{
	// e.g., ["echo", "hello"]
	char				**args;
	// Linked list of redirections (using your t_redir)
	t_redir				*redirects;
	// Next command in the chain
	struct s_command	*next;
}						t_command;

typedef struct s_token
{
	t_token_type		type;
	// The actual string value of the token
	char				*value;
	// For creating a linked list of tokens
	struct s_token		*next;
}						t_token;

// tokenizer functions
t_token				*parse_input_to_tokens(const char *input);
t_token				*create_token(char *content, t_token_type token_type);
void				token_lstadd_back(t_token **token_ls, t_token *new_token);
int					create_token_and_lstadd_back(char *content,
						t_token_type token_type, t_token **token_ls);
t_token_type		identify_token_operator(char **str);
bool 				validate_syntax(t_token **tokens);

// cleanup tokens
void				free_string_array(char **array);
void				free_token_list(t_token **token_lst);

// command parser
t_command			*parse_command(t_token **tokens);
t_command			*init_command(t_token *start);
t_command			*create_commandlst(t_token **tokens);
void				free_commands(t_command *cmd);
void				free_redir(t_redir **redir);
void				free_token(t_token **token);
bool 				is_redirection(t_token_type type);
void				add_command(t_command **cmd_list, t_command *new_cmd);
t_command			*create_command(t_token *start);

// redirection functions
t_redir				*create_redir(t_token **token);
void				add_redir(t_redir **redir_list, t_redir *new_redir);
bool				is_redirection(t_token_type type);

// handler tokens
int					handle_operator(t_token **token_list, char **input_ptr);
int					handle_quoted_string(t_token **token_list,
						char **input_ptr);
int					handle_word(t_token **token_list, char **input_ptr);

// char utils
bool				is_operator(char c);
bool				is_quote(char c);
bool				is_space(char c);
bool				is_space_quote_operator(char c);

// Global variable for exit status
extern int			g_exit_status;

// Function prototypes
/* void	setup_signal_handlers(void);
void	cleanup_shell(void); */
#endif