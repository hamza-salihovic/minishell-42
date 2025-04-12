/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 16:59:55 by hasaliho          #+#    #+#             */
/*   Updated: 2025/04/12 18:37:45 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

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

typedef struct s_command {
    char *cmd;              // e.g., "echo"
    char **args;            // e.g., ["echo", "hello"]
    char *input_file;       // For <
    char *output_file;      // For > or >>
    int append;             // 1 if >>, 0 otherwise
    char *heredoc_delim;    // For <<
    struct s_command *next; // For pipes
} t_command;

typedef enum e_token_type {
    TOKEN_NONE,         // Empty
    TOKEN_WORD,         // General words (commands, args, filenames)
    TOKEN_PIPE,         // |
    TOKEN_REDIR_IN,     // <
    TOKEN_REDIR_OUT,    // >
    TOKEN_REDIR_APPEND, // >>
    TOKEN_REDIR_HEREDOC,// <<
    TOKEN_EOF           // Represents the end of the input string
    // I might add others later if needed (e.g., logical operators && ||)
} t_token_type;

typedef struct s_token {
    t_token_type type;
    char *value;          // The actual string value of the token
    struct s_token *next; // For creating a linked list of tokens
} t_token;

//tokenizer functions
t_token *parse_input_to_tokens(const char *input);
t_token *create_token(char *content, t_token_type token_type);
void token_lstadd_back(t_token **token_ls, t_token *new_token);
t_token_type	identify_token_operator(char **str);


// Global variable for exit status
extern int	g_exit_status;

// Function prototypes
/* void	setup_signal_handlers(void);
void	cleanup_shell(void); */

#endif
