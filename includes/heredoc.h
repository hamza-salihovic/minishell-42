/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/13 12:14:00 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/24 10:47:27 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HEREDOC_H
# define HEREDOC_H

# define CONTINUE_HEREDOC 420

//---------------------------STRUCTS---------------------------//

struct	s_command;
struct	s_redir;

//---------------------------FILES---------------------------//
//----------heredoc_core.c----------//

int		heredoc(char **file_name_ptr, char **delimiter);

//----------heredoc_setup.c----------//

int		next_heredoc_redir(struct s_command **command,
			struct s_redir **redirect);
int		count_heredocs(struct s_command *command);
char	**setup_heredocs(struct s_command *command);

//----------heredoc_utils.c----------//

char	*expand_str(char *str);
int		handle_heredoc_signals(char *delimiter, char *input);
bool	has_quotes(char *str);
int		heredoc_cleanup(char ***file_names_ptr);

//----------heredoc_filename_generator.c----------//

char	*generate_unique_heredoc_filename(void);

#endif